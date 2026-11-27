#ifndef AUTOSIM_ECU_CAN_NETWORK_HPP
#define AUTOSIM_ECU_CAN_NETWORK_HPP

#include "can_bus.hpp"
#include "can_monitor.hpp"
#include "ecu_manager.hpp"

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace autosim {

class EcuCanNetwork {
public:
    EcuCanNetwork(
        CanBus& bus,
        EcuManager& manager,
        CanMonitor* monitor = nullptr
    );

    CanBus::NodeId registerEcu(std::uint32_t ecu_id);

    void addSignalRoute(
        std::uint32_t source_ecu_id,
        std::uint32_t destination_ecu_id,
        std::uint16_t can_identifier,
        const std::string& source_signal,
        const std::string& destination_signal
    );

    void process(double timestamp);

    std::size_t nodeCount() const noexcept;
    std::size_t routeCount() const noexcept;

private:
    struct SignalRoute {
        std::uint32_t source_ecu_id;
        std::uint32_t destination_ecu_id;
        std::uint16_t can_identifier;
        std::string source_signal;
        std::string destination_signal;
    };

    static std::vector<std::uint8_t> encodeValue(double value);
    static double decodeValue(const CanFrame& frame);

    CanBus& bus_;
    EcuManager& manager_;
    CanMonitor* monitor_;

    std::map<std::uint32_t, CanBus::NodeId> nodes_;
    std::vector<SignalRoute> routes_;

    std::map<
        std::pair<std::uint32_t, std::uint16_t>,
        std::size_t
    > route_lookup_;
};

} // namespace autosim

#endif
