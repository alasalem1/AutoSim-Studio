#ifndef AUTOSIM_CAN_FRAME_HPP
#define AUTOSIM_CAN_FRAME_HPP

#include <array>
#include <cstdint>
#include <vector>

namespace autosim {

class CanFrame {
public:
    static constexpr std::uint16_t MAX_STANDARD_ID = 0x7FF;
    static constexpr std::uint8_t MAX_DLC = 8;

    CanFrame(
        std::uint16_t identifier,
        const std::vector<std::uint8_t>& payload,
        double timestamp
    );

    std::uint16_t identifier() const noexcept;
    std::uint8_t dlc() const noexcept;
    const std::array<std::uint8_t, MAX_DLC>& data() const noexcept;
    double timestamp() const noexcept;

private:
    std::uint16_t identifier_;
    std::uint8_t dlc_;
    std::array<std::uint8_t, MAX_DLC> data_{};
    double timestamp_;
};

} // namespace autosim

#endif
