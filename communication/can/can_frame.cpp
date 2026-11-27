#include "can_frame.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace autosim {

CanFrame::CanFrame(
    std::uint16_t identifier,
    const std::vector<std::uint8_t>& payload,
    double timestamp
)
    : identifier_(identifier),
      dlc_(static_cast<std::uint8_t>(payload.size())),
      timestamp_(timestamp)
{
    if (identifier > MAX_STANDARD_ID) {
        throw std::invalid_argument(
            "Standard CAN identifier must be between 0x000 and 0x7FF"
        );
    }

    if (payload.size() > MAX_DLC) {
        throw std::invalid_argument(
            "CAN payload cannot exceed 8 bytes"
        );
    }

    if (!std::isfinite(timestamp) || timestamp < 0.0) {
        throw std::invalid_argument(
            "CAN timestamp must be finite and non-negative"
        );
    }

    std::copy(payload.begin(), payload.end(), data_.begin());
}

std::uint16_t CanFrame::identifier() const noexcept
{
    return identifier_;
}

std::uint8_t CanFrame::dlc() const noexcept
{
    return dlc_;
}

const std::array<std::uint8_t, CanFrame::MAX_DLC>&
CanFrame::data() const noexcept
{
    return data_;
}

double CanFrame::timestamp() const noexcept
{
    return timestamp_;
}

} // namespace autosim
