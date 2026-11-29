#include "ecu.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace autosim {

VirtualECU::VirtualECU(
    std::uint32_t id,
    std::string name,
    std::string type,
    EventManager& events
)
    : id_(id),
      name_(std::move(name)),
      type_(std::move(type)),
      state_(EcuState::Offline),
      events_(events)
{
    if (id_ == 0 || name_.empty() || type_.empty()) {
        throw std::invalid_argument("Invalid ECU identity");
    }
}

void VirtualECU::start(double timestamp)
{
    if (state_ == EcuState::Fault) {
        throw std::logic_error("Cannot start an ECU in FAULT state");
    }

    if (state_ == EcuState::Online) {
        return;
    }

    state_ = EcuState::Online;

    events_.publish(
        timestamp,
        "ECU_STARTED",
        name_,
        type_
    );
}

void VirtualECU::stop(double timestamp)
{
    if (state_ == EcuState::Offline) {
        return;
    }

    state_ = EcuState::Offline;

    events_.publish(
        timestamp,
        "ECU_STOPPED",
        name_,
        type_
    );
}

void VirtualECU::setFault(double timestamp)
{
    if (state_ == EcuState::Fault) {
        return;
    }

    state_ = EcuState::Fault;

    events_.publish(
        timestamp,
        "ECU_FAULT",
        name_,
        type_
    );
}

void VirtualECU::setInput(
    const std::string& signal,
    double value
)
{
    if (signal.empty() || !std::isfinite(value)) {
        throw std::invalid_argument("Invalid ECU input signal");
    }

    inputs_[signal] = value;
}

double VirtualECU::input(const std::string& signal) const
{
    const auto it = inputs_.find(signal);

    return it == inputs_.end() ? 0.0 : it->second;
}

double VirtualECU::output(const std::string& signal) const
{
    const auto it = outputs_.find(signal);

    return it == outputs_.end() ? 0.0 : it->second;
}

const std::unordered_map<std::string, double>&
VirtualECU::inputs() const noexcept
{
    return inputs_;
}

const std::unordered_map<std::string, double>&
VirtualECU::outputs() const noexcept
{
    return outputs_;
}

void VirtualECU::setOutput(
    const std::string& signal,
    double value,
    double timestamp
)
{
    if (signal.empty() || !std::isfinite(value)) {
        throw std::invalid_argument("Invalid ECU output signal");
    }

    auto it = outputs_.find(signal);

    if (it != outputs_.end() && it->second == value) {
        return;
    }

    outputs_[signal] = value;

    events_.publish(
        timestamp,
        "ECU_OUTPUT_CHANGED",
        name_,
        signal + "=" + std::to_string(value)
    );
}

std::uint32_t VirtualECU::id() const noexcept
{
    return id_;
}

const std::string& VirtualECU::name() const noexcept
{
    return name_;
}

const std::string& VirtualECU::type() const noexcept
{
    return type_;
}

EcuState VirtualECU::state() const noexcept
{
    return state_;
}

} // namespace autosim
