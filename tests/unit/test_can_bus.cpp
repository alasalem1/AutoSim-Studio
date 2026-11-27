#include "can_bus.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>

using namespace autosim;

int main()
{
    CanBus bus;

    // Test 1: Register multiple CAN nodes.
    const auto ecu_a = bus.registerNode("ECU_A");
    const auto ecu_b = bus.registerNode("ECU_B");
    const auto ecu_c = bus.registerNode("ECU_C");

    assert(bus.nodeCount() == 3);
    assert(ecu_a != ecu_b);
    assert(ecu_b != ecu_c);

    // Test 2: Transmit a frame to other registered nodes.
    CanFrame frame(
        0x123,
        {0x02, 0x10, 0x03},
        1.5
    );

    bus.transmit(ecu_a, frame);

    assert(bus.pendingCount(ecu_a) == 0);
    assert(bus.pendingCount(ecu_b) == 1);
    assert(bus.pendingCount(ecu_c) == 1);

    // Test 3: Receive and validate the frame.
    auto received = bus.receive(ecu_b);

    assert(received.has_value());
    assert(received->identifier() == 0x123);
    assert(received->dlc() == 3);
    assert(received->data()[0] == 0x02);
    assert(received->timestamp() == 1.5);

    // Test 4: Receive queues are independent.
    assert(bus.pendingCount(ecu_b) == 0);
    assert(bus.pendingCount(ecu_c) == 1);

    // Test 5: Empty queue returns no frame.
    assert(!bus.receive(ecu_b).has_value());

    // Test 6: Exact identifier filter.
    bus.addFilter(ecu_b, 0x456);

    CanFrame accepted_frame(0x456, {0x11}, 2.0);
    CanFrame rejected_frame(0x457, {0x22}, 2.1);

    bus.transmit(ecu_a, accepted_frame);
    bus.transmit(ecu_a, rejected_frame);

    assert(bus.pendingCount(ecu_b) == 1);

    received = bus.receive(ecu_b);
    assert(received.has_value());
    assert(received->identifier() == 0x456);

    // Test 7: Masked identifier filter.
    bus.clearFilters(ecu_b);
    bus.addFilter(ecu_b, 0x120, 0x7F0);

    bus.transmit(ecu_a, CanFrame(0x123, {}, 3.0));
    bus.transmit(ecu_a, CanFrame(0x12A, {}, 3.1));
    bus.transmit(ecu_a, CanFrame(0x130, {}, 3.2));

    assert(bus.pendingCount(ecu_b) == 2);

    bus.receive(ecu_b);
    bus.receive(ecu_b);

    // Test 8: Clear filters to accept all identifiers.
    bus.clearFilters(ecu_b);

    bus.transmit(ecu_a, CanFrame(0x700, {}, 4.0));

    assert(bus.pendingCount(ecu_b) == 1);

    // Test 9: Preserve message transmission order.
    bus.receive(ecu_b);

    bus.transmit(ecu_a, CanFrame(0x100, {}, 5.0));
    bus.transmit(ecu_a, CanFrame(0x200, {}, 6.0));

    auto first = bus.receive(ecu_b);
    auto second = bus.receive(ecu_b);

    assert(first.has_value());
    assert(second.has_value());
    assert(first->identifier() == 0x100);
    assert(second->identifier() == 0x200);

    // Test 10: Reject unknown senders.
    bool unknown_sender_rejected = false;

    try {
        bus.transmit(9999, frame);
    } catch (const std::out_of_range&) {
        unknown_sender_rejected = true;
    }

    assert(unknown_sender_rejected);

    // Test 11: Reject invalid filters.
    bool invalid_filter_rejected = false;

    try {
        bus.addFilter(ecu_b, 0x800);
    } catch (const std::invalid_argument&) {
        invalid_filter_rejected = true;
    }

    assert(invalid_filter_rejected);

    // Test 12: Unregister a node.
    bus.unregisterNode(ecu_c);
    assert(bus.nodeCount() == 2);

    bool unknown_receiver_rejected = false;

    try {
        bus.receive(ecu_c);
    } catch (const std::out_of_range&) {
        unknown_receiver_rejected = true;
    }

    assert(unknown_receiver_rejected);

    std::cout << "Virtual CAN bus tests: PASS" << std::endl;
    std::cout << "Node registration, transmission, reception, "
              << "filtering and queue ordering validated."
              << std::endl;

    return 0;
}
