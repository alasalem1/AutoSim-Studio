import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window

    visible: true
    width: 1600
    height: 980
    minimumWidth: 1100
    minimumHeight: 720
    title: "AutoSim Studio | Automotive Engineering Cockpit"
    color: "#edf1f7"

    property color navy: "#14243b"
    property color secondary: "#718096"
    property color blue: "#2563eb"
    property color green: "#059669"
    property color orange: "#d97706"
    property color borderColor: "#dfe6ef"
    property color panel: "#ffffff"
    property color darkPanel: "#17263d"

    component PanelCard: Rectangle {
        color: panel
        radius: 12
        border.color: borderColor
        border.width: 1
    }

    component SectionTitle: Text {
        color: navy
        font.pixelSize: 13
        font.bold: true
    }

    component SmallLabel: Text {
        color: secondary
        font.pixelSize: 10
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 18
        spacing: 13

        // =====================================================
        // TOP APPLICATION BAR
        // =====================================================
        PanelCard {
            Layout.fillWidth: true
            Layout.preferredHeight: 70

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 20
                anchors.rightMargin: 20
                spacing: 14

                Rectangle {
                    width: 42
                    height: 42
                    radius: 10
                    color: "#e8f0ff"

                    Text {
                        anchors.centerIn: parent
                        text: "AS"
                        color: blue
                        font.pixelSize: 17
                        font.bold: true
                    }
                }

                ColumnLayout {
                    spacing: 2

                    Text {
                        text: "AUTOSIM STUDIO"
                        color: navy
                        font.pixelSize: 18
                        font.bold: true
                        font.letterSpacing: 1
                    }

                    SmallLabel {
                        text: "VIRTUAL AUTOMOTIVE ENGINEERING PLATFORM"
                    }
                }

                Item { Layout.fillWidth: true }

                Rectangle {
                    radius: 8
                    color: "#f1f5f9"
                    Layout.preferredWidth: 115
                    Layout.preferredHeight: 34

                    Text {
                        anchors.centerIn: parent
                        text: "QEMU / HOST"
                        color: secondary
                        font.pixelSize: 9
                        font.bold: true
                    }
                }

                Rectangle {
                    radius: 8
                    color: dashboardController.simulationRunning
                           ? "#e8f7ef"
                           : dashboardController.simulationPaused
                             ? "#fff7e8" : "#f1f5f9"
                    Layout.preferredWidth: 145
                    Layout.preferredHeight: 34

                    Row {
                        anchors.centerIn: parent
                        spacing: 7

                        Rectangle {
                            width: 8
                            height: 8
                            radius: 4
                            anchors.verticalCenter: parent.verticalCenter
                            color: dashboardController.simulationRunning
                                   ? green
                                   : dashboardController.simulationPaused
                                     ? orange : "#94a3b8"
                        }

                        Text {
                            text: dashboardController.simulationStatus
                            color: dashboardController.simulationRunning
                                   ? green
                                   : dashboardController.simulationPaused
                                     ? orange : secondary
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }
                }
            }
        }

        // =====================================================
        // MAIN THREE-COLUMN ENGINEERING COCKPIT
        // =====================================================
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 13

            // =================================================
            // LEFT: SIMULATION AND VEHICLE CONTROLS
            // =================================================
            PanelCard {
                Layout.preferredWidth: 320
                Layout.fillHeight: true

                ScrollView {
                    id: leftPanelScrollView
                    anchors.fill: parent
                    clip: true
                    padding: 15
                    contentWidth: availableWidth
                    contentHeight: leftPanelContent.implicitHeight
                    ScrollBar.vertical.policy: ScrollBar.AsNeeded

                    ColumnLayout {
                        id: leftPanelContent
                        width: leftPanelScrollView.availableWidth
                        spacing: 12

                    SectionTitle {
                        text: "SIMULATION CONTROL"
                    }

                    SmallLabel {
                        text: "Virtual vehicle execution"
                    }

                    Button {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 38
                        text: "START SIMULATION"
                        enabled: !dashboardController.simulationRunning
                                 && !dashboardController.simulationPaused
                        onClicked: dashboardController.startSimulation()

                        contentItem: Text {
                            text: parent.text
                            color: "white"
                            font.pixelSize: 10
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }

                        background: Rectangle {
                            radius: 7
                            color: parent.enabled ? blue : "#aab8ca"
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 6

                        Button {
                            Layout.fillWidth: true
                            text: "PAUSE"
                            enabled: dashboardController.simulationRunning
                            onClicked: dashboardController.pauseSimulation()

                            background: Rectangle {
                                radius: 6
                                color: parent.enabled ? "#fff1d6" : "#f1f5f9"
                                border.color: "#f2d7a2"
                            }

                            contentItem: Text {
                                text: parent.text
                                color: "#a16207"
                                font.pixelSize: 9
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }

                        Button {
                            Layout.fillWidth: true
                            text: "RESUME"
                            enabled: dashboardController.simulationPaused
                            onClicked: dashboardController.resumeSimulation()

                            background: Rectangle {
                                radius: 6
                                color: parent.enabled ? "#dcfce7" : "#f1f5f9"
                                border.color: "#bbebce"
                            }

                            contentItem: Text {
                                text: parent.text
                                color: green
                                font.pixelSize: 9
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }
                    }

                    Button {
                        Layout.fillWidth: true
                        text: "RESET SIMULATION"
                        onClicked: dashboardController.resetSimulation()

                        background: Rectangle {
                            radius: 6
                            color: "#f1f5f9"
                            border.color: borderColor
                        }

                        contentItem: Text {
                            text: parent.text
                            color: navy
                            font.pixelSize: 9
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: borderColor
                    }

                    SectionTitle {
                        text: "VEHICLE LIGHTING"
                    }

                    SmallLabel {
                        text: "Driver lighting requests"
                    }

                    Button {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 40
                        checkable: true
                        checked: dashboardController.lowBeamRequested
                        text: checked ? "LOW BEAM       ON" : "LOW BEAM       OFF"
                        onClicked: dashboardController.setLowBeam(checked)

                        background: Rectangle {
                            radius: 7
                            color: parent.checked ? "#dcfce7" : "#f6f8fb"
                            border.color: parent.checked ? "#86d5a9" : borderColor
                        }

                        contentItem: Text {
                            text: parent.text
                            color: parent.checked ? green : secondary
                            font.pixelSize: 10
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    Button {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 40
                        checkable: true
                        checked: dashboardController.leftIndicatorRequested
                        text: checked ? "LEFT SIGNAL      ON" : "LEFT SIGNAL      OFF"
                        onClicked: dashboardController.setLeftIndicator(checked)

                        background: Rectangle {
                            radius: 7
                            color: parent.checked ? "#fff1d6" : "#f6f8fb"
                            border.color: parent.checked ? "#f4cd83" : borderColor
                        }

                        contentItem: Text {
                            text: parent.text
                            color: parent.checked ? orange : secondary
                            font.pixelSize: 10
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    Button {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 40
                        checkable: true
                        checked: dashboardController.rightIndicatorRequested
                        text: checked ? "RIGHT SIGNAL     ON" : "RIGHT SIGNAL     OFF"
                        onClicked: dashboardController.setRightIndicator(checked)

                        background: Rectangle {
                            radius: 7
                            color: parent.checked ? "#fff1d6" : "#f6f8fb"
                            border.color: parent.checked ? "#f4cd83" : borderColor
                        }

                        contentItem: Text {
                            text: parent.text
                            color: parent.checked ? orange : secondary
                            font.pixelSize: 10
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    Button {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 40
                        checkable: true
                        checked: dashboardController.hazardLightsRequested
                        text: checked ? "HAZARD LIGHTS   ON" : "HAZARD LIGHTS   OFF"
                        onClicked: dashboardController.setHazardLights(checked)

                        background: Rectangle {
                            radius: 7
                            color: parent.checked ? "#ffedd5" : "#f6f8fb"
                            border.color: parent.checked ? "#fdba74" : borderColor
                        }

                        contentItem: Text {
                            text: parent.text
                            color: parent.checked ? "#c2410c" : secondary
                            font.pixelSize: 10
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    SectionTitle {
                        text: "WEATHER & VISIBILITY"
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel {
                            text: "RAIN INTENSITY"
                        }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: Math.round(dashboardController.rainIntensity) + " %"
                            color: navy
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    Slider {
                        id: rainSlider
                        Layout.fillWidth: true
                        Layout.preferredHeight: 20
                        from: 0
                        to: 100
                        stepSize: 1
                        value: dashboardController.rainIntensity
                        onMoved: dashboardController.setRainIntensity(value)
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel {
                            text: "AMBIENT LIGHT"
                        }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: Math.round(dashboardController.ambientLightLux) + " lux"
                            color: navy
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    Slider {
                        id: ambientLightSlider
                        Layout.fillWidth: true
                        Layout.preferredHeight: 20
                        from: 0
                        to: 1000
                        stepSize: 10
                        value: dashboardController.ambientLightLux
                        onMoved: dashboardController.setAmbientLightLux(value)
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 5

                        Text {
                            text: "WIPERS"
                            color: secondary
                            font.pixelSize: 9
                            font.bold: true
                        }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: ["OFF", "LOW", "MEDIUM", "HIGH"][dashboardController.wiperLevel]
                            color: dashboardController.wiperLevel > 0 ? blue : secondary
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 5

                        Text {
                            text: "AUTO HEADLIGHTS"
                            color: secondary
                            font.pixelSize: 9
                            font.bold: true
                        }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: dashboardController.automaticHeadlightsActive ? "ON" : "OFF"
                            color: dashboardController.automaticHeadlightsActive ? green : secondary
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: borderColor
                    }

                    SectionTitle {
                        text: "ANTI-LOCK BRAKING SYSTEM"
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        SmallLabel { text: "BRAKE PRESSURE" }
                        Item { Layout.fillWidth: true }
                        Text {
                            text: Math.round(dashboardController.brakePressure) + " %"
                            color: navy
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    Slider {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 20
                        from: 0
                        to: 100
                        stepSize: 1
                        value: dashboardController.brakePressure
                        onMoved: dashboardController.setBrakePressure(value)
                    }

                    Button {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 36
                        checkable: true
                        checked: dashboardController.wheelLockSimulation
                        text: checked ? "WHEEL LOCK SIMULATION: ON"
                                      : "SIMULATE WHEEL LOCK"
                        onClicked: dashboardController.setWheelLockSimulation(checked)

                        background: Rectangle {
                            radius: 7
                            color: parent.checked ? "#fee2e2" : "#f6f8fb"
                            border.color: parent.checked ? "#fca5a5" : borderColor
                        }

                        contentItem: Text {
                            text: parent.text
                            color: parent.checked ? "#b91c1c" : secondary
                            font.pixelSize: 9
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        SmallLabel { text: "WHEEL LOCK" }
                        Item { Layout.fillWidth: true }
                        Text {
                            text: dashboardController.wheelLockDetected ? "DETECTED" : "NORMAL"
                            color: dashboardController.wheelLockDetected ? "#dc2626" : green
                            font.pixelSize: 9
                            font.bold: true
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 54
                        radius: 7
                        color: dashboardController.absActive ? "#fee2e2" : "#e8f7ef"
                        border.color: dashboardController.absActive ? "#fca5a5" : "#bbebce"

                        Column {
                            anchors.centerIn: parent
                            spacing: 3
                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: dashboardController.absActive
                                      ? "ABS INTERVENTION ACTIVE" : "ABS STANDBY"
                                color: dashboardController.absActive ? "#b91c1c" : green
                                font.pixelSize: 10
                                font.bold: true
                            }
                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: "BRAKE COMMAND: " +
                                      Math.round(dashboardController.brakePressureCommand) + " %"
                                color: navy
                                font.pixelSize: 9
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: borderColor
                    }

                    SectionTitle {
                        text: "VEHICLE SYSTEMS"
                    }

                    SectionTitle {
                        text: "ENGINE CONTROL MODULE"
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel { text: "ENGINE STATUS" }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: dashboardController.engineFault ? "OVERHEAT"
                                  : dashboardController.engineRunning ? "RUNNING"
                                  : "STOPPED"
                            color: dashboardController.engineFault ? "#dc2626"
                                  : dashboardController.engineRunning ? green
                                  : secondary
                            font.pixelSize: 9
                            font.bold: true
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 7

                        Rectangle {
                            Layout.fillWidth: true
                            height: 48
                            radius: 7
                            color: "#f6f8fb"
                            border.color: borderColor

                            Column {
                                anchors.centerIn: parent
                                spacing: 3

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: Math.round(dashboardController.engineRpm).toLocaleString()
                                    color: navy
                                    font.pixelSize: 16
                                    font.bold: true
                                }

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "ENGINE RPM"
                                    color: secondary
                                    font.pixelSize: 8
                                    font.bold: true
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            height: 48
                            radius: 7
                            color: "#f6f8fb"
                            border.color: borderColor

                            Column {
                                anchors.centerIn: parent
                                spacing: 3

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: dashboardController.engineTemperatureC.toFixed(1) + " °C"
                                    color: dashboardController.engineFault ? "#dc2626" : navy
                                    font.pixelSize: 16
                                    font.bold: true
                                }

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: "ENGINE TEMP"
                                    color: secondary
                                    font.pixelSize: 8
                                    font.bold: true
                                }
                            }
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel { text: "THROTTLE POSITION" }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: Math.round(dashboardController.throttlePosition) + " %"
                            color: navy
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    Button {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 36
                        checkable: true
                        checked: dashboardController.engineIgnitionRequested
                        text: checked ? "ENGINE IGNITION: ON"
                                      : "START ENGINE"

                        onClicked: dashboardController.setEngineIgnition(checked)

                        background: Rectangle {
                            radius: 7
                            color: parent.checked ? "#e8f7ef" : "#f6f8fb"
                            border.color: parent.checked ? "#bbebce" : borderColor
                        }

                        contentItem: Text {
                            text: parent.text
                            color: parent.checked ? green : secondary
                            font.pixelSize: 9
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel { text: "ACCELERATOR PEDAL" }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: Math.round(dashboardController.acceleratorPedal) + " %"
                            color: navy
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    Slider {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 20
                        from: 0
                        to: 100
                        stepSize: 1
                        value: dashboardController.acceleratorPedal
                        enabled: dashboardController.engineIgnitionRequested
                        onMoved: dashboardController.setAcceleratorPedal(value)
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: borderColor
                    }

                    SectionTitle {
                        text: "TRANSMISSION CONTROL MODULE"
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        Button {
                            Layout.fillWidth: true
                            Layout.minimumWidth: 42
                            Layout.preferredHeight: 36
                            text: "P"
                            checkable: true
                            checked: dashboardController.gearSelectorRequest === 0
                            onClicked: dashboardController.setGearSelector(0)
                        }

                        Button {
                            Layout.fillWidth: true
                            Layout.minimumWidth: 42
                            Layout.preferredHeight: 36
                            text: "R"
                            checkable: true
                            checked: dashboardController.gearSelectorRequest === 1
                            onClicked: dashboardController.setGearSelector(1)
                        }

                        Button {
                            Layout.fillWidth: true
                            Layout.minimumWidth: 42
                            Layout.preferredHeight: 36
                            text: "N"
                            checkable: true
                            checked: dashboardController.gearSelectorRequest === 2
                            onClicked: dashboardController.setGearSelector(2)
                        }

                        Button {
                            Layout.fillWidth: true
                            Layout.minimumWidth: 42
                            Layout.preferredHeight: 36
                            text: "D"
                            checkable: true
                            checked: dashboardController.gearSelectorRequest === 3
                            onClicked: dashboardController.setGearSelector(3)
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel { text: "VEHICLE SPEED" }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: Math.round(dashboardController.vehicleSpeedKph) + " km/h"
                            color: navy
                            font.pixelSize: 10
                            font.bold: true
                        }
                    }

                    Slider {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 20
                        from: 0
                        to: 160
                        stepSize: 1
                        value: dashboardController.vehicleSpeedKph
                        onMoved: dashboardController.setVehicleSpeedKph(value)
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        SmallLabel {
                            text: "POSITION: " + ["P", "R", "N", "D"][
                                Math.max(0, Math.min(3, dashboardController.transmissionPosition))]
                        }

                        SmallLabel {
                            text: "GEAR: " + (dashboardController.transmissionGear < 0
                                              ? "R" : dashboardController.transmissionGear)
                        }

                        SmallLabel {
                            text: "RATIO: " + dashboardController.transmissionRatio.toFixed(2)
                        }
                    }

                    Text {
                        Layout.fillWidth: true
                        text: dashboardController.transmissionFault
                              ? "TRANSMISSION: REQUEST REJECTED"
                              : "TRANSMISSION: READY"
                        color: dashboardController.transmissionFault ? "#b91c1c" : green
                        font.pixelSize: 9
                        font.bold: true
                    }

                    SmallLabel {
                        text: "ADDITIONAL VEHICLE SYSTEMS"
                    }

                    SectionTitle {
                        text: "STEERING CONTROL MODULE"
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel { text: "STEERING STATUS" }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: Math.abs(dashboardController.steeringAngleDeg) < 0.5
                                  ? "CENTER"
                                  : dashboardController.steeringAngleDeg < 0
                                    ? "LEFT" : "RIGHT"
                            color: green
                            font.pixelSize: 9
                            font.bold: true
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 48
                        radius: 7
                        color: "#f6f8fb"
                        border.color: borderColor

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 12
                            anchors.rightMargin: 12

                            ColumnLayout {
                                spacing: 2

                                Text {
                                    text: dashboardController.steeringAngleDeg.toFixed(1) + "°"
                                    color: navy
                                    font.pixelSize: 19
                                    font.bold: true
                                }

                                Text {
                                    text: "STEERING ANGLE"
                                    color: secondary
                                    font.pixelSize: 8
                                    font.bold: true
                                }
                            }

                            Item { Layout.fillWidth: true }

                            Text {
                                text: Math.round(dashboardController.steeringWheelInput) + " %"
                                color: navy
                                font.pixelSize: 15
                                font.bold: true
                            }
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel { text: "STEERING WHEEL INPUT" }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: "−100% / +100%"
                            color: secondary
                            font.pixelSize: 8
                        }
                    }

                    Slider {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 20
                        from: -100
                        to: 100
                        stepSize: 1
                        value: dashboardController.steeringWheelInput
                        onMoved: dashboardController.setSteeringWheelInput(value)
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        Text {
                            text: "FULL LEFT"
                            color: secondary
                            font.pixelSize: 8
                        }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: "CENTER"
                            color: secondary
                            font.pixelSize: 8
                        }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: "FULL RIGHT"
                            color: secondary
                            font.pixelSize: 8
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: borderColor
                    }

                    SectionTitle {
                        text: "DOOR CONTROL MODULE"
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel { text: "CENTRAL LOCKING STATUS" }

                        Item { Layout.fillWidth: true }

                        Text {
                            text: dashboardController.allDoorsLocked
                                  ? "ALL LOCKED"
                                  : "UNLOCKED / PARTIAL"
                            color: dashboardController.allDoorsLocked ? green : orange
                            font.pixelSize: 8
                            font.bold: true
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 7

                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 32
                            text: "LOCK ALL"
                            onClicked: dashboardController.setCentralLock(true)

                            background: Rectangle {
                                radius: 6
                                color: "#e8f7ef"
                                border.color: "#bbebce"
                            }

                            contentItem: Text {
                                text: parent.text
                                color: green
                                font.pixelSize: 9
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }

                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 32
                            text: "UNLOCK ALL"
                            onClicked: dashboardController.setCentralLock(false)

                            background: Rectangle {
                                radius: 6
                                color: "#fff7ed"
                                border.color: "#fed7aa"
                            }

                            contentItem: Text {
                                text: parent.text
                                color: orange
                                font.pixelSize: 9
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }
                    }

                    Repeater {
                        model: [
                            { label: "FRONT LEFT", index: 0 },
                            { label: "FRONT RIGHT", index: 1 },
                            { label: "REAR LEFT", index: 2 },
                            { label: "REAR RIGHT", index: 3 }
                        ]

                        delegate: RowLayout {
                            required property var modelData
                            Layout.fillWidth: true
                            spacing: 6

                            Text {
                                text: modelData.label
                                color: navy
                                font.pixelSize: 9
                                font.bold: true
                                Layout.fillWidth: true
                            }

                            Text {
                                text: {
                                    switch (modelData.index) {
                                    case 0: return dashboardController.frontLeftDoorLocked ? "LOCKED" : "UNLOCKED"
                                    case 1: return dashboardController.frontRightDoorLocked ? "LOCKED" : "UNLOCKED"
                                    case 2: return dashboardController.rearLeftDoorLocked ? "LOCKED" : "UNLOCKED"
                                    default: return dashboardController.rearRightDoorLocked ? "LOCKED" : "UNLOCKED"
                                    }
                                }
                                color: {
                                    switch (modelData.index) {
                                    case 0: return dashboardController.frontLeftDoorLocked ? green : orange
                                    case 1: return dashboardController.frontRightDoorLocked ? green : orange
                                    case 2: return dashboardController.rearLeftDoorLocked ? green : orange
                                    default: return dashboardController.rearRightDoorLocked ? green : orange
                                    }
                                }
                                font.pixelSize: 8
                                font.bold: true
                            }

                            Button {
                                Layout.preferredWidth: 68
                                Layout.preferredHeight: 27

                                property bool doorLocked: {
                                    switch (modelData.index) {
                                    case 0: return dashboardController.frontLeftDoorLocked
                                    case 1: return dashboardController.frontRightDoorLocked
                                    case 2: return dashboardController.rearLeftDoorLocked
                                    default: return dashboardController.rearRightDoorLocked
                                    }
                                }

                                text: doorLocked ? "UNLOCK" : "LOCK"
                                onClicked: dashboardController.setDoorLock(
                                               modelData.index, !doorLocked)

                                background: Rectangle {
                                    radius: 5
                                    color: parent.doorLocked ? "#fff7ed" : "#e8f7ef"
                                    border.color: parent.doorLocked ? "#fed7aa" : "#bbebce"
                                }

                                contentItem: Text {
                                    text: parent.text
                                    color: parent.doorLocked ? orange : green
                                    font.pixelSize: 8
                                    font.bold: true
                                    horizontalAlignment: Text.AlignHCenter
                                    verticalAlignment: Text.AlignVCenter
                                }
                            }
                        }
                    }

                    Item { Layout.fillHeight: true }

                    Text {
                        text: "AUTOSIM STUDIO  /  CONTROL"
                        color: "#94a3b8"
                        font.pixelSize: 8
                        font.letterSpacing: 0.5
                    }
                    }
                }
            }

            // =================================================
            // CENTER: 3D VEHICLE AND ECU VIEW
            // =================================================
            PanelCard {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumWidth: 420

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 13
                    spacing: 9

                    RowLayout {
                        Layout.fillWidth: true

                        ColumnLayout {
                            spacing: 2

                            SectionTitle {
                                text: "3D VEHICLE ENVIRONMENT"
                            }

                            SmallLabel {
                                text: "Interactive virtual vehicle visualization"
                            }
                        }

                        Item { Layout.fillWidth: true }

                        Rectangle {
                            radius: 6
                            color: "#e8f7ef"
                            width: 82
                            height: 26

                            Text {
                                anchors.centerIn: parent
                                text: "3D VIEW"
                                color: green
                                font.pixelSize: 9
                                font.bold: true
                            }
                        }
                    }

                    Vehicle3D {
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        lowBeamActive: dashboardController.lowBeamActive
                        leftIndicatorActive: dashboardController.leftIndicatorActive
                        rightIndicatorActive: dashboardController.rightIndicatorActive

                        vehicleSpeedKph: dashboardController.vehicleSpeedKph
                        steeringAngleDeg: dashboardController.steeringAngleDeg
                        transmissionPosition: dashboardController.transmissionPosition
                        simulationRunning: dashboardController.simulationRunning

                        selectedEcuId: dashboardController.selectedEcuId
                        ecuInventory: dashboardController.ecuInventory
                        canActive: dashboardController.totalFrames > 0

                        onEcuSelected: function(id) {
                            dashboardController.selectEcu(id)
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 43
                        radius: 7
                        color: "#f3f6fa"

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 10
                            anchors.rightMargin: 10
                            spacing: 12

                            Text {
                                text: "CAMERA"
                                color: secondary
                                font.pixelSize: 8
                                font.bold: true
                            }

                            Text {
                                text: "Drag to rotate"
                                color: navy
                                font.pixelSize: 9
                            }

                            Text {
                                text: "Scroll to zoom"
                                color: navy
                                font.pixelSize: 9
                            }

                            Item { Layout.fillWidth: true }

                            Text {
                                text: "ECU MARKERS: NEXT MILESTONE"
                                color: secondary
                                font.pixelSize: 8
                                font.bold: true
                            }
                        }
                    }
                }
            }

            // =================================================
            // RIGHT: NETWORK AND ECU MONITORING
            // =================================================
            PanelCard {
                Layout.preferredWidth: 340
                Layout.fillHeight: true

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 13
                    spacing: 10

                    SectionTitle {
                        text: "NETWORK MONITOR"
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel {
                            text: "Virtual CAN communication"
                            Layout.fillWidth: true
                        }

                        Rectangle {
                            width: 65
                            height: 23
                            radius: 6
                            color: dashboardController.simulationRunning
                                   ? "#dcfce7" : "#f1f5f9"

                            Text {
                                anchors.centerIn: parent
                                text: dashboardController.simulationRunning
                                      ? "ACTIVE" : "IDLE"
                                color: dashboardController.simulationRunning
                                       ? green : secondary
                                font.pixelSize: 8
                                font.bold: true
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: borderColor
                    }

                    SectionTitle {
                        text: "REGISTERED ECUs"
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 85
                        clip: true
                        spacing: 5
                        model: dashboardController.ecuInventory

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 48
                            radius: 7
                            color: dashboardController.selectedEcuId === modelData.id
                                   ? "#eaf1ff" : "#f5f8fc"
                            border.color: dashboardController.selectedEcuId === modelData.id
                                          ? blue : borderColor

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 8
                                anchors.rightMargin: 8
                                spacing: 8

                                Rectangle {
                                    width: 43
                                    height: 31
                                    radius: 5
                                    color: "#e1eaff"

                                    Text {
                                        anchors.centerIn: parent
                                        text: modelData.idLabel
                                        color: blue
                                        font.pixelSize: 8
                                        font.bold: true
                                    }
                                }

                                ColumnLayout {
                                    spacing: 2
                                    Layout.fillWidth: true

                                    Text {
                                        text: modelData.name
                                        color: navy
                                        font.pixelSize: 9
                                        font.bold: true
                                        elide: Text.ElideRight
                                        Layout.fillWidth: true
                                    }

                                    Text {
                                        text: modelData.type
                                        color: secondary
                                        font.pixelSize: 7
                                        elide: Text.ElideRight
                                        Layout.fillWidth: true
                                    }
                                }

                                Text {
                                    text: modelData.state
                                    color: modelData.state === "ONLINE" ? green
                                           : modelData.state === "FAULT" ? "#dc2626"
                                           : secondary
                                    font.pixelSize: 7
                                    font.bold: true
                                }
                            }

                            MouseArea {
                                anchors.fill: parent
                                onClicked: dashboardController.selectEcu(modelData.id)
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 190
                        radius: 8
                        color: "#f7f9fc"
                        border.color: borderColor
                        clip: true

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 9
                            spacing: 6

                            RowLayout {
                                Layout.fillWidth: true

                                SectionTitle {
                                    text: "ECU IDENTITY"
                                    Layout.fillWidth: true
                                }

                                Text {
                                    text: dashboardController.selectedEcuDetails.available
                                          ? "SELECTED" : "NOT AVAILABLE"
                                    color: blue
                                    font.pixelSize: 7
                                    font.bold: true
                                }
                            }

                            Text {
                                Layout.fillWidth: true
                                text: dashboardController.selectedEcuDetails.available
                                      ? dashboardController.selectedEcuDetails.name
                                      : "Select a registered ECU"
                                color: navy
                                font.pixelSize: 12
                                font.bold: true
                                elide: Text.ElideRight
                            }

                            Text {
                                Layout.fillWidth: true
                                text: dashboardController.selectedEcuDetails.available
                                      ? "ID: " + dashboardController.selectedEcuDetails.id
                                        + "   |   " + dashboardController.selectedEcuDetails.type
                                      : "No ECU selected"
                                color: secondary
                                font.pixelSize: 8
                                wrapMode: Text.WordWrap
                            }

                            Rectangle {
                                Layout.fillWidth: true
                                height: 1
                                color: borderColor
                            }

                            Text {
                                text: "INPUT SIGNALS"
                                color: secondary
                                font.pixelSize: 8
                                font.bold: true
                            }

                            ListView {
                                Layout.fillWidth: true
                                Layout.preferredHeight: 55
                                clip: true
                                model: dashboardController.selectedEcuDetails.inputs || []

                                delegate: RowLayout {
                                    width: ListView.view.width
                                    height: 17

                                    Text {
                                        text: modelData.name
                                        color: navy
                                        font.pixelSize: 8
                                        Layout.fillWidth: true
                                        elide: Text.ElideRight
                                    }

                                    Text {
                                        text: Number(modelData.value).toFixed(2)
                                        color: blue
                                        font.family: "monospace"
                                        font.pixelSize: 8
                                    }
                                }
                            }

                            Text {
                                text: "OUTPUT SIGNALS"
                                color: secondary
                                font.pixelSize: 8
                                font.bold: true
                            }

                            ListView {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                clip: true
                                model: dashboardController.selectedEcuDetails.outputs || []

                                delegate: RowLayout {
                                    width: ListView.view.width
                                    height: 17

                                    Text {
                                        text: modelData.name
                                        color: navy
                                        font.pixelSize: 8
                                        Layout.fillWidth: true
                                        elide: Text.ElideRight
                                    }

                                    Text {
                                        text: Number(modelData.value).toFixed(2)
                                        color: green
                                        font.family: "monospace"
                                        font.pixelSize: 8
                                    }
                                }
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: borderColor
                    }

                    SectionTitle {
                        text: "CAN IDENTIFIERS"
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SmallLabel {
                            text: "CAN ID"
                            Layout.fillWidth: true
                        }

                        SmallLabel {
                            text: "FRAMES"
                            Layout.preferredWidth: 65
                        }

                        SmallLabel {
                            text: "LAST SEEN"
                            Layout.preferredWidth: 70
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 80
                        clip: true
                        spacing: 4
                        model: dashboardController.identifierStats

                        delegate: RowLayout {
                            width: ListView.view.width
                            height: 27
                            spacing: 4

                            Text {
                                text: modelData.canId
                                color: blue
                                font.family: "monospace"
                                font.pixelSize: 9
                                font.bold: true
                                Layout.fillWidth: true
                            }

                            Text {
                                text: modelData.count
                                color: navy
                                font.pixelSize: 9
                                Layout.preferredWidth: 65
                            }

                            Text {
                                text: modelData.lastSeen
                                color: secondary
                                font.pixelSize: 8
                                Layout.preferredWidth: 70
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: borderColor
                    }

                    RowLayout {
                        Layout.fillWidth: true

                        SectionTitle {
                            text: "LIVE CAN TRACE"
                            Layout.fillWidth: true
                        }

                        SmallLabel {
                            text: "LATEST FRAMES"
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 25
                        radius: 5
                        color: "#eef2f7"

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 6

                            Text {
                                text: "TIME"
                                Layout.preferredWidth: 48
                                color: secondary
                                font.pixelSize: 8
                                font.bold: true
                            }

                            Text {
                                text: "ID"
                                Layout.preferredWidth: 49
                                color: secondary
                                font.pixelSize: 8
                                font.bold: true
                            }

                            Text {
                                text: "DATA"
                                Layout.fillWidth: true
                                color: secondary
                                font.pixelSize: 8
                                font.bold: true
                            }
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 3
                        model: dashboardController.recentFrames

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 30
                            radius: 4
                            color: index % 2 === 0 ? "#f7f9fc" : "#ffffff"

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 6
                                anchors.rightMargin: 6
                                spacing: 3

                                Text {
                                    text: modelData.timestamp
                                    Layout.preferredWidth: 48
                                    color: secondary
                                    font.family: "monospace"
                                    font.pixelSize: 8
                                }

                                Text {
                                    text: modelData.canId
                                    Layout.preferredWidth: 49
                                    color: blue
                                    font.family: "monospace"
                                    font.pixelSize: 8
                                    font.bold: true
                                }

                                Text {
                                    text: modelData.data
                                    Layout.fillWidth: true
                                    color: "#047857"
                                    font.family: "monospace"
                                    font.pixelSize: 8
                                    elide: Text.ElideRight
                                }
                            }
                        }
                    }

                    SmallLabel {
                        text: "Frames displayed from the C++ CAN monitor"
                        wrapMode: Text.WordWrap
                        Layout.fillWidth: true
                    }
                }
            }
        }

        // =====================================================
        // BOTTOM: LIVE SIMULATION METRICS
        // =====================================================
        GridLayout {
            Layout.fillWidth: true
            columns: 4
            columnSpacing: 10
            rowSpacing: 8

            Repeater {
                model: [
                    {
                        label: "REGISTERED ECUs",
                        value: dashboardController.ecuCount,
                        unit: "Virtual control units",
                        accent: "#2563eb"
                    },
                    {
                        label: "CAN ROUTES",
                        value: dashboardController.routeCount,
                        unit: "Signal routes",
                        accent: "#7c3aed"
                    },
                    {
                        label: "TRANSMITTED FRAMES",
                        value: dashboardController.totalFrames,
                        unit: "CAN messages",
                        accent: "#059669"
                    },
                    {
                        label: "SIMULATION TIME",
                        value: dashboardController.simulationTime,
                        unit: "Elapsed virtual time",
                        accent: "#d97706"
                    }
                ]

                delegate: PanelCard {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 77

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 13
                        anchors.rightMargin: 13
                        spacing: 10

                        Rectangle {
                            width: 4
                            height: 40
                            radius: 2
                            color: modelData.accent
                        }

                        ColumnLayout {
                            spacing: 2
                            Layout.fillWidth: true

                            Text {
                                text: modelData.label
                                color: secondary
                                font.pixelSize: 8
                                font.bold: true
                            }

                            Text {
                                text: modelData.unit
                                color: secondary
                                font.pixelSize: 8
                            }
                        }

                        Text {
                            text: modelData.value
                            color: navy
                            font.pixelSize: 20
                            font.bold: true
                        }
                    }
                }
            }
        }

        Text {
            Layout.fillWidth: true
            text: "AUTOSIM STUDIO  |  C++ VIRTUAL ECU SIMULATION  |  QT QUICK 3D"
            color: "#94a3b8"
            font.pixelSize: 8
            font.letterSpacing: 1
            horizontalAlignment: Text.AlignHCenter
        }
    }
}
