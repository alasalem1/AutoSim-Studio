#include "door_control_module.hpp"
#include "event_manager.hpp"

#include <cassert>
#include <iostream>

using namespace autosim;

int main() {
    EventManager events;
    DoorControlModule doors(events);

    // ECU identity and initial state.
    assert(doors.id() == 8);
    assert(doors.state() == EcuState::Offline);

    assert(doors.output("door_fl_locked") == 0.0);
    assert(doors.output("door_fr_locked") == 0.0);
    assert(doors.output("door_rl_locked") == 0.0);
    assert(doors.output("door_rr_locked") == 0.0);
    assert(doors.output("all_doors_locked") == 0.0);

    doors.start(0.0);

    // Central locking: lock all four doors.
    doors.setInput("central_lock_request", 1.0);
    doors.process(0.1);

    assert(doors.output("door_fl_locked") == 1.0);
    assert(doors.output("door_fr_locked") == 1.0);
    assert(doors.output("door_rl_locked") == 1.0);
    assert(doors.output("door_rr_locked") == 1.0);
    assert(doors.output("all_doors_locked") == 1.0);

    // One-shot command: the next tick preserves the locked state.
    doors.process(0.2);
    assert(doors.output("all_doors_locked") == 1.0);

    // Individually unlock the front-left door.
    doors.setInput("door_fl_lock_request", 0.0);
    doors.process(0.3);

    assert(doors.output("door_fl_locked") == 0.0);
    assert(doors.output("door_fr_locked") == 1.0);
    assert(doors.output("door_rl_locked") == 1.0);
    assert(doors.output("door_rr_locked") == 1.0);
    assert(doors.output("all_doors_locked") == 0.0);

    // Individually lock the front-left door again.
    doors.setInput("door_fl_lock_request", 1.0);
    doors.process(0.4);

    assert(doors.output("all_doors_locked") == 1.0);

    // Central unlocking.
    doors.setInput("central_lock_request", 0.0);
    doors.process(0.5);

    assert(doors.output("door_fl_locked") == 0.0);
    assert(doors.output("door_fr_locked") == 0.0);
    assert(doors.output("door_rl_locked") == 0.0);
    assert(doors.output("door_rr_locked") == 0.0);
    assert(doors.output("all_doors_locked") == 0.0);

    // An individual command can override a central command.
    doors.setInput("central_lock_request", 1.0);
    doors.setInput("door_rr_lock_request", 0.0);
    doors.process(0.6);

    assert(doors.output("door_fl_locked") == 1.0);
    assert(doors.output("door_fr_locked") == 1.0);
    assert(doors.output("door_rl_locked") == 1.0);
    assert(doors.output("door_rr_locked") == 0.0);
    assert(doors.output("all_doors_locked") == 0.0);

    // Invalid commands are ignored.
    doors.setInput("central_lock_request", 2.0);
    doors.setInput("door_rr_lock_request", 2.0);
    doors.process(0.7);

    assert(doors.output("door_fl_locked") == 1.0);
    assert(doors.output("door_fr_locked") == 1.0);
    assert(doors.output("door_rl_locked") == 1.0);
    assert(doors.output("door_rr_locked") == 0.0);

    // A faulted ECU must not change its outputs.
    doors.setFault(0.8);
    doors.setInput("central_lock_request", 0.0);
    doors.process(0.9);

    assert(doors.output("door_fl_locked") == 1.0);
    assert(doors.output("door_fr_locked") == 1.0);
    assert(doors.output("door_rl_locked") == 1.0);
    assert(doors.output("door_rr_locked") == 0.0);

    // Reset returns every door to unlocked.
    doors.reset(1.0);

    assert(doors.output("door_fl_locked") == 0.0);
    assert(doors.output("door_fr_locked") == 0.0);
    assert(doors.output("door_rl_locked") == 0.0);
    assert(doors.output("door_rr_locked") == 0.0);
    assert(doors.output("all_doors_locked") == 0.0);

    std::cout << "Door Control Module tests: PASS\n";
    std::cout << "Central locking and unlocking: PASS\n";
    std::cout << "Individual door control: PASS\n";
    std::cout << "Door state and fault handling: PASS\n";

    return 0;
}
