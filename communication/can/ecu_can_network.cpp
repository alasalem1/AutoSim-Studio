#include "ecu_can_network.hpp"

#include <cmath>
#include <cstring>
#include <stdexcept>

namespace autosim {

EcuCanNetwork::EcuCanNetwork(
    CanBus& bus,
    EcuManager& manager,
    CanMonitor* monitor
)
    : bus_(bus),
      manager_(manager),
      monitor_(monitor) {
}

CanBus::NodeId EcuCanNetwork::registerEcu(
    std::uint32_t ecu_id
) {
    VirtualECU* ecu = manager_.find(ecu_id);

    if (ecu == nullptr) {
        throw std::out_of_range(
            "Cannot register an ECU that does not exist"
        );
    }

    if (nodes_.count(ecu_id) != 0) {
        throw std::invalid_argument(
            "ECU is already registered in the CAN network"
        );
    }

    const auto node_id = bus_.registerNode(ecu->name());

    nodes_.emplace(ecu_id, node_id);

    return node_id;
}

void EcuCanNetwork::addSignalRoute(
    std::uint32_t source_ecu_id,
    std::uint32_t destination_ecu_id,
    std::uint16_t can_identifier,
    const std::string& source_signal,
    const std::string& destination_signal
) {
    if (source_ecu_id == destination_ecu_id) {
        throw std::invalid_argument(
            "CAN signal route requires different source and destination ECUs"
        );
    }

    if (can_identifier > CanFrame::MAX_STANDARD_ID) {
        throw std::invalid_argument(
            "CAN identifier must be an 11-bit standard identifier"
        );
    }

    if (source_signal.empty() || destination_signal.empty()) {
        throw std::invalid_argument(
            "CAN signal names cannot be empty"
        );
    }

    if (nodes_.count(source_ecu_id) == 0 ||
        nodes_.count(destination_ecu_id) == 0) {
        throw std::out_of_range(
            "Both ECUs must be registered in the CAN network"
        );
    }

    const auto key = std::make_pair(
        destination_ecu_id,
        can_identifier
    );

    if (route_lookup_.count(key) != 0) {
        throw std::invalid_argument(
            "A CAN identifier is already assigned to this destination ECU"
        );
    }

    const std::size_t route_index = routes_.size();

    routes_.push_back({
        source_ecu_id,
        destination_ecu_id,
        can_identifier,
        source_signal,
        destination_signal
    });

    try {
        bus_.addFilter(
            nodes_.at(destination_ecu_id),
            can_identifier
        );

        route_lookup_.emplace(key, route_index);
    } catch (...) {
        routes_.pop_back();
        throw;
    }
}

std::vector<std::uint8_t> EcuCanNetwork::encodeValue(
    double value
) {
    if (!std::isfinite(value)) {
        throw std::invalid_argument(
            "Cannot transmit a non-finite ECU signal"
        );
    }

    static_assert(sizeof(double) == sizeof(std::uint64_t),
                  "CAN signal encoding requires a 64-bit double");

    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));

    std::vector<std::uint8_t> payload(CanFrame::MAX_DLC);

    // Explicit big-endian IEEE-754 representation.
    for (std::size_t i = 0; i < payload.size(); ++i) {
        const unsigned int shift =
            static_cast<unsigned int>((7 - i) * 8);

        payload[i] = static_cast<std::uint8_t>(
            (bits >> shift) & 0xFFu
        );
    }

    return payload;
}

double EcuCanNetwork::decodeValue(const CanFrame& frame) {
    if (frame.dlc() != CanFrame::MAX_DLC) {
        throw std::invalid_argument(
            "ECU signal CAN frame must contain exactly 8 bytes"
        );
    }

    std::uint64_t bits = 0;

    for (std::size_t i = 0; i < CanFrame::MAX_DLC; ++i) {
        bits = (bits << 8) | frame.data()[i];
    }

    double value = 0.0;
    std::memcpy(&value, &bits, sizeof(value));

    if (!std::isfinite(value)) {
        throw std::invalid_argument(
            "Received CAN signal is not finite"
        );
    }

    return value;
}

void EcuCanNetwork::process(double timestamp) {
    if (!std::isfinite(timestamp) || timestamp < 0.0) {
        throw std::invalid_argument(
            "CAN network timestamp must be finite and non-negative"
        );
    }

    // Phase 1: publish online ECU signals.
    for (const auto& route : routes_) {
        VirtualECU* source = manager_.find(
            route.source_ecu_id
        );

        VirtualECU* destination = manager_.find(
            route.destination_ecu_id
        );

        if (source == nullptr || destination == nullptr) {
            continue;
        }

        if (source->state() != EcuState::Online ||
            destination->state() != EcuState::Online) {
            continue;
        }

        const auto payload = encodeValue(
            source->output(route.source_signal)
        );

        const CanFrame frame(
            route.can_identifier,
            payload,
            timestamp
        );

        bus_.transmit(
            nodes_.at(route.source_ecu_id),
            frame
        );

        if (monitor_ != nullptr) {
            monitor_->recordTransmission(frame);
        }
    }

    // Phase 2: deliver received CAN signals to destination ECUs.
    for (const auto& node_entry : nodes_) {
        const std::uint32_t destination_ecu_id =
            node_entry.first;

        VirtualECU* destination = manager_.find(
            destination_ecu_id
        );

        if (destination == nullptr ||
            destination->state() != EcuState::Online) {
            continue;
        }

        while (auto frame = bus_.receive(node_entry.second)) {
            const auto key = std::make_pair(
                destination_ecu_id,
                frame->identifier()
            );

            const auto route_it = route_lookup_.find(key);

            if (route_it == route_lookup_.end()) {
                continue;
            }

            const SignalRoute& route =
                routes_.at(route_it->second);

            destination->setInput(
                route.destination_signal,
                decodeValue(*frame)
            );
        }
    }
}

std::size_t EcuCanNetwork::nodeCount() const noexcept {
    return nodes_.size();
}

std::size_t EcuCanNetwork::routeCount() const noexcept {
    return routes_.size();
}

} // namespace autosim
