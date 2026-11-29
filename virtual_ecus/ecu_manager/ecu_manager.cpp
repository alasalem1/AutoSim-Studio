#include "ecu_manager.hpp"

#include <stdexcept>
#include <utility>

namespace autosim {

VirtualECU& EcuManager::registerEcu(
    std::unique_ptr<VirtualECU> ecu
)
{
    if (!ecu) {
        throw std::invalid_argument("Cannot register a null ECU");
    }

    const auto id = ecu->id();

    if (ecus_.count(id) != 0) {
        throw std::invalid_argument("Duplicate ECU identifier");
    }

    auto result = ecus_.emplace(id, std::move(ecu));

    return *result.first->second;
}

VirtualECU* EcuManager::find(std::uint32_t id) noexcept
{
    const auto it = ecus_.find(id);

    return it == ecus_.end() ? nullptr : it->second.get();
}

const VirtualECU* EcuManager::find(std::uint32_t id) const noexcept
{
    const auto it = ecus_.find(id);

    return it == ecus_.end() ? nullptr : it->second.get();
}

void EcuManager::processAll(double timestamp)
{
    for (auto& entry : ecus_) {
        auto& ecu = *entry.second;

        if (ecu.state() == EcuState::Online) {
            ecu.process(timestamp);
        }
    }
}

std::size_t EcuManager::count() const noexcept
{
    return ecus_.size();
}

const std::map<std::uint32_t, std::unique_ptr<VirtualECU>>&
EcuManager::all() const noexcept
{
    return ecus_;
}

} // namespace autosim
