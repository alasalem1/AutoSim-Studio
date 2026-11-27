#include "can_frame.hpp"

#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

using autosim::CanFrame;

int main()
{
    // Test 1: Create a valid CAN frame.
    CanFrame frame(
        0x123,
        {0x02, 0x10, 0x03},
        1.5
    );

    assert(frame.identifier() == 0x123);
    assert(frame.dlc() == 3);
    assert(frame.data()[0] == 0x02);
    assert(frame.data()[1] == 0x10);
    assert(frame.data()[2] == 0x03);
    assert(frame.timestamp() == 1.5);

    // Test 2: Accept the maximum standard CAN identifier.
    CanFrame max_id_frame(0x7FF, {}, 0.0);
    assert(max_id_frame.identifier() == 0x7FF);
    assert(max_id_frame.dlc() == 0);

    // Test 3: Accept an eight-byte payload.
    CanFrame full_frame(
        0x100,
        {1, 2, 3, 4, 5, 6, 7, 8},
        2.0
    );
    assert(full_frame.dlc() == 8);
    assert(full_frame.data()[7] == 8);

    // Test 4: Reject an identifier outside the standard CAN range.
    bool invalid_id_rejected = false;

    try {
        CanFrame invalid(0x800, {}, 0.0);
    } catch (const std::invalid_argument&) {
        invalid_id_rejected = true;
    }

    assert(invalid_id_rejected);

    // Test 5: Reject a payload larger than eight bytes.
    bool invalid_payload_rejected = false;

    try {
        CanFrame invalid(
            0x123,
            {1, 2, 3, 4, 5, 6, 7, 8, 9},
            0.0
        );
    } catch (const std::invalid_argument&) {
        invalid_payload_rejected = true;
    }

    assert(invalid_payload_rejected);

    // Test 6: Reject negative timestamps.
    bool negative_timestamp_rejected = false;

    try {
        CanFrame invalid(0x123, {}, -1.0);
    } catch (const std::invalid_argument&) {
        negative_timestamp_rejected = true;
    }

    assert(negative_timestamp_rejected);

    // Test 7: Reject non-finite timestamps.
    bool non_finite_timestamp_rejected = false;

    try {
        CanFrame invalid(
            0x123,
            {},
            std::numeric_limits<double>::infinity()
        );
    } catch (const std::invalid_argument&) {
        non_finite_timestamp_rejected = true;
    }

    assert(non_finite_timestamp_rejected);

    std::cout << "CAN frame tests: PASS" << std::endl;
    std::cout << "Validated standard identifiers, payloads and timestamps."
              << std::endl;

    return 0;
}
