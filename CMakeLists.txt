cmake_minimum_required(VERSION 3.20)

project(AutoSimStudio
    VERSION 1.0.0
    DESCRIPTION "Virtual Automotive ECU and Vehicle Network Simulation Platform"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(autosim_core
    core/simulation_engine/simulation_engine.cpp
    core/event_manager/event_manager.cpp
    core/scheduler/scheduler.cpp
    communication/can/can_frame.cpp
    communication/can/can_monitor.cpp
    visualization/dashboard/can_dashboard.cpp
    communication/can/can_bus.cpp
    communication/can/ecu_can_network.cpp
    core/ecu_integration/ecu_integration.cpp
    virtual_ecus/ecu.cpp
    virtual_ecus/ecu_manager/ecu_manager.cpp
    virtual_ecus/bcm/bcm.cpp
    virtual_ecus/abs/abs_ecu.cpp
    virtual_ecus/engine/engine_control_module.cpp
    virtual_ecus/steering/steering_control_module.cpp
    virtual_ecus/doors/door_control_module.cpp
    virtual_ecus/transmission/transmission_control_module.cpp
    virtual_ecus/lighting_ecu/lighting_ecu.cpp
    virtual_ecus/rain_sensor/rain_sensor.cpp
    virtual_ecus/vehicle_input_ecu.cpp
)

target_include_directories(autosim_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/visualization/dashboard
)

target_include_directories(autosim_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/core/simulation_engine
        ${CMAKE_CURRENT_SOURCE_DIR}/core/event_manager
        ${CMAKE_CURRENT_SOURCE_DIR}/core/scheduler
        ${CMAKE_CURRENT_SOURCE_DIR}/core/ecu_integration
        ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus
        ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/ecu_manager
        ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/bcm
)

target_include_directories(autosim_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/communication/can
)

target_compile_options(autosim_core
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

add_executable(autosim-studio
    core/simulation_engine/main.cpp
)

target_link_libraries(autosim-studio
    PRIVATE autosim_core
)

enable_testing()

function(add_autosim_test test_name test_source)
    add_executable(${test_name} ${test_source})

    target_link_libraries(${test_name}
        PRIVATE autosim_core
    )

    add_test(
        NAME ${test_name}
        COMMAND ${test_name}
    )
endfunction()

add_autosim_test(
    test_simulation_engine
    tests/unit/test_simulation_engine.cpp
)

add_autosim_test(
    test_event_manager
    tests/unit/test_event_manager.cpp
)

add_autosim_test(
    test_scheduler
    tests/unit/test_scheduler.cpp
)

add_autosim_test(
    test_virtual_ecu
    tests/unit/test_virtual_ecu.cpp
)

add_autosim_test(
    test_lighting_rain_ecus
    tests/unit/test_lighting_rain_ecus.cpp
)

# Include directories for additional virtual ECUs
target_include_directories(autosim_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/lighting_ecu
    ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/rain_sensor
)

target_include_directories(autosim_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/abs
)

target_include_directories(autosim_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/engine
    ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/steering
    ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/doors
    ${CMAKE_CURRENT_SOURCE_DIR}/virtual_ecus/transmission
)

add_autosim_test(
    test_abs_ecu
    tests/unit/test_abs_ecu.cpp
)

add_autosim_test(
    test_engine_control_module
    tests/unit/test_engine_control_module.cpp
)

add_autosim_test(
    test_steering_control_module
    tests/unit/test_steering_control_module.cpp
)

add_autosim_test(
    test_door_control_module
    tests/unit/test_door_control_module.cpp
)

add_autosim_test(
    test_transmission_control_module
    tests/unit/test_transmission_control_module.cpp
)

add_autosim_test(
    test_rain_bcm_integration
    tests/integration/test_rain_bcm_integration.cpp
)

add_autosim_test(
    test_rain_bcm_can_integration
    tests/integration/test_rain_bcm_can_integration.cpp
)

add_autosim_test(
    test_can_frame
    tests/unit/test_can_frame.cpp
)

add_autosim_test(
    test_can_bus
    tests/unit/test_can_bus.cpp
)

add_autosim_test(
    test_ecu_can_network
    tests/integration/test_ecu_can_network.cpp
)

add_autosim_test(
    test_multi_ecu_can_network
    tests/integration/test_multi_ecu_can_network.cpp
)

add_autosim_test(
    test_can_monitor
    tests/unit/test_can_monitor.cpp
)

add_autosim_test(
    test_can_monitor_integration
    tests/integration/test_can_monitor_integration.cpp
)

add_autosim_test(
    test_can_dashboard
    tests/unit/test_can_dashboard.cpp
)


add_executable(can-dashboard-demo
    visualization/dashboard/can_dashboard_demo.cpp
)

target_link_libraries(can-dashboard-demo
    PRIVATE autosim_core
)

option(AUTOSIM_BUILD_GUI "Build the Qt Quick dashboard" ON)

if(AUTOSIM_BUILD_GUI)
# Qt Quick graphical dashboard
find_package(Qt6 6.2 REQUIRED COMPONENTS Quick Qml Quick3D)

set(CMAKE_AUTOMOC ON)

qt_add_executable(autosim-gui
    visualization/dashboard/qt/main.cpp
    visualization/dashboard/qt/dashboard_controller.cpp
    visualization/dashboard/qt/dashboard_controller.hpp
)

qt_add_qml_module(autosim-gui
    URI AutoSim.Gui
    VERSION 1.0
    QML_FILES
        visualization/dashboard/qt/Main.qml
        visualization/dashboard/qt/Vehicle3D.qml
)

target_link_libraries(autosim-gui
    PRIVATE
        autosim_core
        Qt6::Quick
        Qt6::Qml
        Qt6::Quick3D
)

target_compile_definitions(autosim-gui PRIVATE
    AUTOSIM_VEHICLE_MODEL="${CMAKE_CURRENT_SOURCE_DIR}/assets/vehicles/ghost-sedan-wheels.glb"
)

endif()

add_autosim_test(
    test_engine_can_integration
    tests/integration/test_engine_can_integration.cpp
)

add_autosim_test(
    test_steering_can_integration
    tests/integration/test_steering_can_integration.cpp
)

add_autosim_test(
    test_door_can_integration
    tests/integration/test_door_can_integration.cpp
)

add_autosim_test(
    test_transmission_can_integration
    tests/integration/test_transmission_can_integration.cpp
)
