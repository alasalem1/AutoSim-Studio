#pragma once

#include "event_manager.hpp"

#include <cstdint>
#include <string>
#include <unordered_map>

namespace autosim {

enum class EcuState {
    Offline,
    Online,
    Fault
};

class VirtualECU {
public:
    VirtualECU(
        std::uint32_t id,
        std::string name,
        std::string type,
        EventManager& events
    );

    virtual ~VirtualECU() = default;

    VirtualECU(const VirtualECU&) = delete;
    VirtualECU& operator=(const VirtualECU&) = delete;

    void start(double timestamp);
    void stop(double timestamp);
    void setFault(double timestamp);

    void setInput(
        const std::string& signal,
        double value
    );

    double input(const std::string& signal) const;
    double output(const std::string& signal) const;
    const std::unordered_map<std::string, double>& inputs() const noexcept;
    const std::unordered_map<std::string, double>& outputs() const noexcept;

    std::uint32_t id() const noexcept;
    const std::string& name() const noexcept;
    const std::string& type() const noexcept;

    EcuState state() const noexcept;

    virtual void process(double timestamp) = 0;

protected:
    void setOutput(
        const std::string& signal,
        double value,
        double timestamp
    );

private:
    std::uint32_t id_;
    std::string name_;
    std::string type_;

    EcuState state_;

    EventManager& events_;

    std::unordered_map<std::string, double> inputs_;
    std::unordered_map<std::string, double> outputs_;
};

} // namespace autosim
