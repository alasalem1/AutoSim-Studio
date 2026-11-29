#pragma once

#include "ecu.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <map>

namespace autosim {

class EcuManager {
public:
    VirtualECU& registerEcu(std::unique_ptr<VirtualECU> ecu);

    VirtualECU* find(std::uint32_t id) noexcept;

    const VirtualECU* find(std::uint32_t id) const noexcept;

    void processAll(double timestamp);

    std::size_t count() const noexcept;

    const std::map<std::uint32_t, std::unique_ptr<VirtualECU>>& all() const noexcept;

private:
    std::map<
        std::uint32_t,
        std::unique_ptr<VirtualECU>
    > ecus_;
};

} // namespace autosim
