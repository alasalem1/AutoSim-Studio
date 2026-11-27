import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window

    visible: true
    width: 1440
    height: 920
    minimumWidth: 900
    minimumHeight: 680

    title: "AutoSim Studio | Automotive Simulation"
    color: "#f3f6fb"

    property color navy: "#14243b"
    property color secondary: "#64748b"
    property color blue: "#2563eb"
    property color green: "#059669"
    property color border: "#e5eaf1"
    property color panel: "#ffffff"

    ScrollView {
        id: dashboardScroll
        anchors.fill: parent
        clip: true
        contentWidth: availableWidth

        ColumnLayout {
            width: dashboardScroll.availableWidth - 56
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 22

            // APPLICATION HEADER
            Rectangle {
                Layout.fillWidth: true
                Layout.topMargin: 24
                Layout.preferredHeight: 90
                radius: 15
                color: panel
                border.color: border

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 25
                    anchors.rightMargin: 25
                    spacing: 15

                    // Custom automotive emblem - no initials
                    Rectangle {
                        Layout.preferredWidth: 54
                        Layout.preferredHeight: 54
                        radius: 14
                        color: "#eaf2ff"

                        Item {
                            anchors.centerIn: parent
                            width: 42
                            height: 34

                            // Car roof
                            Rectangle {
                                x: 10
                                y: 3
                                width: 23
                                height: 13
                                radius: 6
                                color: blue
                            }

                            // Windscreen highlight
                            Rectangle {
                                x: 14
                                y: 6
                                width: 15
                                height: 6
                                radius: 3
                                color: "#bfdbfe"
                            }

                            // Car body
                            Rectangle {
                                x: 3
                                y: 14
                                width: 36
                                height: 12
                                radius: 5
                                color: blue
                            }

                            // Headlights
                            Rectangle {
                                x: 4
                                y: 17
                                width: 4
                                height: 4
                                radius: 2
                                color: "#ffffff"
                            }

                            Rectangle {
                                x: 34
                                y: 17
                                width: 4
                                height: 4
                                radius: 2
                                color: "#ffffff"
                            }

                            // Wheels
                            Rectangle {
                                x: 9
                                y: 23
                                width: 8
                                height: 8
                                radius: 4
                                color: navy
                            }

                            Rectangle {
                                x: 27
                                y: 23
                                width: 8
                                height: 8
                                radius: 4
                                color: navy
                            }
                        }
                    }

                    ColumnLayout {
                        spacing: 3

                        Text {
                            text: "AUTOSIM STUDIO"
                            color: navy
                            font.pixelSize: 21
                            font.bold: true
                            font.letterSpacing: 1
                        }

                        Text {
                            text: "AUTOMOTIVE SIMULATION PLATFORM"
                            color: secondary
                            font.pixelSize: 10
                            font.letterSpacing: 1.5
                        }
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Rectangle {
                        Layout.preferredWidth: 145
                        Layout.preferredHeight: 36
                        radius: 18
                        color: dashboardController.simulationRunning
                               ? "#e8f7ef"
                               : dashboardController.simulationPaused
                                 ? "#fff7ed" : "#f1f5f9"
                        border.color: dashboardController.simulationRunning
                                      ? "#c5ead5"
                                      : dashboardController.simulationPaused
                                        ? "#fed7aa" : "#e2e8f0"

                        Row {
                            anchors.centerIn: parent
                            spacing: 8

                            Rectangle {
                                width: 8
                                height: 8
                                radius: 4
                                color: dashboardController.simulationRunning
                                       ? "#059669"
                                       : dashboardController.simulationPaused
                                         ? "#d97706" : "#94a3b8"
                                anchors.verticalCenter: parent.verticalCenter
                            }

                            Text {
                                text: "SIMULATION " + dashboardController.simulationStatus
                                color: dashboardController.simulationRunning
                                       ? "#059669"
                                       : dashboardController.simulationPaused
                                         ? "#d97706" : "#64748b"
                                font.pixelSize: 10
                                font.bold: true
                            }
                        }
                    }
                }
            }

            // PAGE INTRODUCTION
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 5

                Text {
                    text: "Vehicle Network Overview"
                    color: navy
                    font.pixelSize: 25
                    font.bold: true
                }

                Text {
                    text: "Real-time monitoring of virtual ECUs and automotive CAN communication"
                    color: secondary
                    font.pixelSize: 12
                }
            }


            // SIMULATION CONTROL PANEL
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 104
                radius: 14
                color: panel
                border.color: border

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 22
                    anchors.rightMargin: 22
                    spacing: 12

                    ColumnLayout {
                        spacing: 5

                        Text {
                            text: "Simulation Controls"
                            color: navy
                            font.pixelSize: 15
                            font.bold: true
                        }

                        Text {
                            text: "Control the virtual vehicle and CAN network"
                            color: secondary
                            font.pixelSize: 11
                        }
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Button {
                        text: "START"
                        Layout.preferredWidth: 92
                        Layout.preferredHeight: 42
                        enabled: !dashboardController.simulationRunning
                                 && !dashboardController.simulationPaused
                        onClicked: dashboardController.startSimulation()

                        contentItem: Text {
                            text: parent.text
                            color: "#ffffff"
                            font.pixelSize: 11
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }

                        background: Rectangle {
                            radius: 8
                            color: parent.enabled ? "#2563eb" : "#cbd5e1"
                        }
                    }

                    Button {
                        text: "PAUSE"
                        Layout.preferredWidth: 92
                        Layout.preferredHeight: 42
                        enabled: dashboardController.simulationRunning
                        onClicked: dashboardController.pauseSimulation()

                        contentItem: Text {
                            text: parent.text
                            color: "#ffffff"
                            font.pixelSize: 11
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }

                        background: Rectangle {
                            radius: 8
                            color: parent.enabled ? "#d97706" : "#cbd5e1"
                        }
                    }

                    Button {
                        text: "RESUME"
                        Layout.preferredWidth: 92
                        Layout.preferredHeight: 42
                        enabled: dashboardController.simulationPaused
                        onClicked: dashboardController.resumeSimulation()

                        contentItem: Text {
                            text: parent.text
                            color: "#ffffff"
                            font.pixelSize: 11
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }

                        background: Rectangle {
                            radius: 8
                            color: parent.enabled ? "#059669" : "#cbd5e1"
                        }
                    }

                    Button {
                        text: "RESET"
                        Layout.preferredWidth: 92
                        Layout.preferredHeight: 42
                        onClicked: dashboardController.resetSimulation()

                        contentItem: Text {
                            text: parent.text
                            color: "#ffffff"
                            font.pixelSize: 11
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }

                        background: Rectangle {
                            radius: 8
                            color: "#475569"
                        }
                    }
                }
            }

            // VEHICLE LIGHTING CONTROLS
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 176
                radius: 14
                color: panel
                border.color: border

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 14

                    ColumnLayout {
                        spacing: 4

                        Text {
                            text: "Vehicle Lighting Controls"
                            color: navy
                            font.pixelSize: 15
                            font.bold: true
                        }

                        Text {
                            text: "Control the virtual vehicle lighting system"
                            color: secondary
                            font.pixelSize: 11
                        }
                    }

                    GridLayout {
                        Layout.fillWidth: true
                        columns: width < 850 ? 2 : 4
                        columnSpacing: 12
                        rowSpacing: 10

                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 48
                            checkable: true
                            checked: dashboardController.lowBeamRequested
                            text: checked ? "LOW BEAM  •  ON" : "LOW BEAM  •  OFF"
                            onClicked: dashboardController.setLowBeam(checked)

                            contentItem: Text {
                                text: parent.text
                                color: parent.checked ? "#047857" : "#475569"
                                font.pixelSize: 11
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }

                            background: Rectangle {
                                radius: 8
                                color: parent.checked ? "#dcfce7" : "#f1f5f9"
                                border.color: parent.checked ? "#059669" : border
                            }
                        }

                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 48
                            checkable: true
                            checked: dashboardController.leftIndicatorRequested
                            text: checked ? "LEFT INDICATOR  •  ON" : "LEFT INDICATOR  •  OFF"
                            onClicked: dashboardController.setLeftIndicator(checked)

                            contentItem: Text {
                                text: parent.text
                                color: parent.checked ? "#047857" : "#475569"
                                font.pixelSize: 11
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }

                            background: Rectangle {
                                radius: 8
                                color: parent.checked ? "#dcfce7" : "#f1f5f9"
                                border.color: parent.checked ? "#059669" : border
                            }
                        }

                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 48
                            checkable: true
                            checked: dashboardController.rightIndicatorRequested
                            text: checked ? "RIGHT INDICATOR  •  ON" : "RIGHT INDICATOR  •  OFF"
                            onClicked: dashboardController.setRightIndicator(checked)

                            contentItem: Text {
                                text: parent.text
                                color: parent.checked ? "#047857" : "#475569"
                                font.pixelSize: 11
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }

                            background: Rectangle {
                                radius: 8
                                color: parent.checked ? "#dcfce7" : "#f1f5f9"
                                border.color: parent.checked ? "#059669" : border
                            }
                        }

                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 48
                            checkable: true
                            checked: dashboardController.hazardLightsRequested
                            text: checked ? "HAZARD LIGHTS  •  ON" : "HAZARD LIGHTS  •  OFF"
                            onClicked: dashboardController.setHazardLights(checked)

                            contentItem: Text {
                                text: parent.text
                                color: parent.checked ? "#b45309" : "#475569"
                                font.pixelSize: 11
                                font.bold: true
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }

                            background: Rectangle {
                                radius: 8
                                color: parent.checked ? "#fef3c7" : "#f1f5f9"
                                border.color: parent.checked ? "#d97706" : border
                            }
                        }
                    }
                }
            }

            // KPI CARDS
            GridLayout {
                Layout.fillWidth: true
                columns: width < 1050 ? 2 : 4
                columnSpacing: 15
                rowSpacing: 15

                Repeater {
                    model: [
                        {
                            label: "REGISTERED ECUs",
                            value: dashboardController.ecuCount,
                            unit: "Virtual control units",
                            accent: "#2563eb",
                            symbol: "ECU"
                        },
                        {
                            label: "CAN ROUTES",
                            value: dashboardController.routeCount,
                            unit: "Configured signal routes",
                            accent: "#7c3aed",
                            symbol: "CAN"
                        },
                        {
                            label: "TRANSMITTED FRAMES",
                            value: dashboardController.totalFrames,
                            unit: "Messages transmitted",
                            accent: "#059669",
                            symbol: "TX"
                        },
                        {
                            label: "SIMULATION TIME",
                            value: dashboardController.simulationTime,
                            unit: "Elapsed simulation time",
                            accent: "#d97706",
                            symbol: "TIME"
                        }
                    ]

                    delegate: Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 145
                        radius: 14
                        color: panel
                        border.color: border

                        ColumnLayout {
                            anchors.fill: parent
                            anchors.margins: 19
                            spacing: 9

                            RowLayout {
                                Layout.fillWidth: true

                                Text {
                                    text: modelData.label
                                    color: secondary
                                    font.pixelSize: 10
                                    font.bold: true
                                    font.letterSpacing: 0.7
                                    Layout.fillWidth: true
                                }

                                Rectangle {
                                    width: 34
                                    height: 30
                                    radius: 8
                                    color: "#f1f5f9"

                                    Text {
                                        anchors.centerIn: parent
                                        text: modelData.symbol
                                        color: modelData.accent
                                        font.pixelSize: 9
                                        font.bold: true
                                    }
                                }
                            }

                            Text {
                                text: modelData.value
                                color: navy
                                font.pixelSize: 29
                                font.bold: true
                            }

                            Text {
                                text: modelData.unit
                                color: secondary
                                font.pixelSize: 10
                            }

                            Rectangle {
                                Layout.fillWidth: true
                                height: 3
                                radius: 2
                                color: "#eef2f7"

                                Rectangle {
                                    width: parent.width * 0.42
                                    height: parent.height
                                    radius: 2
                                    color: modelData.accent
                                }
                            }
                        }
                    }
                }
            }

            // NETWORK AND ECU PANELS
            GridLayout {
                Layout.fillWidth: true
                columns: width < 1050 ? 1 : 2
                columnSpacing: 16
                rowSpacing: 16

                // CAN IDENTIFIER STATISTICS
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 290
                    radius: 14
                    color: panel
                    border.color: border

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 21
                        spacing: 15

                        ColumnLayout {
                            spacing: 4

                            Text {
                                text: "CAN NETWORK"
                                color: navy
                                font.pixelSize: 14
                                font.bold: true
                            }

                            Text {
                                text: "Message activity by CAN identifier"
                                color: secondary
                                font.pixelSize: 10
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            height: 1
                            color: border
                        }

                        RowLayout {
                            Layout.fillWidth: true

                            Text {
                                text: "IDENTIFIER"
                                Layout.fillWidth: true
                                color: secondary
                                font.pixelSize: 9
                                font.bold: true
                            }

                            Text {
                                text: "FRAMES"
                                Layout.preferredWidth: 75
                                color: secondary
                                font.pixelSize: 9
                                font.bold: true
                            }

                            Text {
                                text: "LAST SEEN"
                                Layout.preferredWidth: 85
                                color: secondary
                                font.pixelSize: 9
                                font.bold: true
                            }
                        }

                        Repeater {
                            model: dashboardController.identifierStats

                            delegate: RowLayout {
                                Layout.fillWidth: true
                                spacing: 8

                                Rectangle {
                                    Layout.preferredWidth: 70
                                    Layout.preferredHeight: 27
                                    radius: 6
                                    color: "#eff6ff"

                                    Text {
                                        anchors.centerIn: parent
                                        text: modelData.canId
                                        color: blue
                                        font.family: "monospace"
                                        font.pixelSize: 11
                                        font.bold: true
                                    }
                                }

                                Item {
                                    Layout.fillWidth: true
                                }

                                Text {
                                    text: modelData.count
                                    Layout.preferredWidth: 75
                                    color: navy
                                    font.pixelSize: 12
                                    font.bold: true
                                }

                                Text {
                                    text: modelData.lastSeen
                                    Layout.preferredWidth: 85
                                    color: secondary
                                    font.pixelSize: 10
                                }
                            }
                        }

                        Item {
                            Layout.fillHeight: true
                        }
                    }
                }

                // LIGHTING ECU
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 290
                    radius: 14
                    color: panel
                    border.color: border

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 21
                        spacing: 14

                        RowLayout {
                            Layout.fillWidth: true

                            ColumnLayout {
                                spacing: 4

                                Text {
                                    text: "LIGHTING CONTROL"
                                    color: navy
                                    font.pixelSize: 14
                                    font.bold: true
                                }

                                Text {
                                    text: "ECU 02  /  BODY CONTROL NETWORK"
                                    color: secondary
                                    font.pixelSize: 9
                                }
                            }

                            Item {
                                Layout.fillWidth: true
                            }

                            Rectangle {
                                width: 60
                                height: 27
                                radius: 7
                                color: "#eff6ff"

                                Text {
                                    anchors.centerIn: parent
                                    text: "ECU 02"
                                    color: blue
                                    font.pixelSize: 9
                                    font.bold: true
                                }
                            }
                        }

                        Rectangle {
                            Layout.fillWidth: true
                            height: 1
                            color: border
                        }

                        Repeater {
                            model: [
                                {
                                    name: "Low beam",
                                    active: dashboardController.lowBeamActive
                                },
                                {
                                    name: "Left indicator",
                                    active: dashboardController.leftIndicatorActive
                                },
                                {
                                    name: "Right indicator",
                                    active: dashboardController.rightIndicatorActive
                                }
                            ]

                            delegate: Rectangle {
                                Layout.fillWidth: true
                                Layout.preferredHeight: 48
                                radius: 9
                                color: "#f8fafc"
                                border.color: "#edf1f6"

                                RowLayout {
                                    anchors.fill: parent
                                    anchors.leftMargin: 13
                                    anchors.rightMargin: 13

                                    Text {
                                        text: modelData.name
                                        color: navy
                                        font.pixelSize: 12
                                        Layout.fillWidth: true
                                    }

                                    Rectangle {
                                        Layout.preferredWidth: 78
                                        Layout.preferredHeight: 26
                                        radius: 7
                                        color: modelData.active ? "#dcfce7" : "#eef2f7"

                                        Text {
                                            anchors.centerIn: parent
                                            text: modelData.active ? "ACTIVE" : "OFF"
                                            color: modelData.active ? green : secondary
                                            font.pixelSize: 9
                                            font.bold: true
                                        }
                                    }
                                }
                            }
                        }

                        Item {
                            Layout.fillHeight: true
                        }
                    }
                }
            }

            // LIVE CAN FRAME MONITOR
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 380
                Layout.bottomMargin: 12
                radius: 14
                color: panel
                border.color: border

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 21
                    spacing: 14

                    RowLayout {
                        Layout.fillWidth: true

                        ColumnLayout {
                            spacing: 4

                            Text {
                                text: "LIVE CAN FRAME MONITOR"
                                color: navy
                                font.pixelSize: 14
                                font.bold: true
                            }

                            Text {
                                text: "Recent messages transmitted across the virtual vehicle network"
                                color: secondary
                                font.pixelSize: 10
                            }
                        }

                        Item {
                            Layout.fillWidth: true
                        }

                        Rectangle {
                            width: 95
                            height: 28
                            radius: 7
                            color: "#e8f7ef"

                            Row {
                                anchors.centerIn: parent
                                spacing: 6

                                Rectangle {
                                    width: 7
                                    height: 7
                                    radius: 4
                                    color: green
                                    anchors.verticalCenter: parent.verticalCenter
                                }

                                Text {
                                    text: "MONITORING"
                                    color: green
                                    font.pixelSize: 9
                                    font.bold: true
                                }
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 1
                        color: border
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        height: 34
                        radius: 6
                        color: "#f1f5f9"

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 11
                            anchors.rightMargin: 11

                            Text {
                                text: "TIMESTAMP"
                                Layout.preferredWidth: 105
                                color: secondary
                                font.pixelSize: 9
                                font.bold: true
                            }

                            Text {
                                text: "CAN ID"
                                Layout.preferredWidth: 90
                                color: secondary
                                font.pixelSize: 9
                                font.bold: true
                            }

                            Text {
                                text: "DLC"
                                Layout.preferredWidth: 55
                                color: secondary
                                font.pixelSize: 9
                                font.bold: true
                            }

                            Text {
                                text: "DATA BYTES"
                                Layout.fillWidth: true
                                color: secondary
                                font.pixelSize: 9
                                font.bold: true
                            }
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 5
                        model: dashboardController.recentFrames

                        delegate: Rectangle {
                            width: ListView.view.width
                            height: 34
                            radius: 6
                            color: index % 2 === 0 ? "#f8fafc" : "#ffffff"

                            RowLayout {
                                anchors.fill: parent
                                anchors.leftMargin: 11
                                anchors.rightMargin: 11

                                Text {
                                    text: modelData.timestamp
                                    Layout.preferredWidth: 105
                                    color: secondary
                                    font.pixelSize: 10
                                    font.family: "monospace"
                                }

                                Text {
                                    text: modelData.canId
                                    Layout.preferredWidth: 90
                                    color: blue
                                    font.pixelSize: 11
                                    font.bold: true
                                    font.family: "monospace"
                                }

                                Text {
                                    text: modelData.dlc
                                    Layout.preferredWidth: 55
                                    color: navy
                                    font.pixelSize: 10
                                }

                                Text {
                                    text: modelData.data
                                    Layout.fillWidth: true
                                    color: "#047857"
                                    font.pixelSize: 10
                                    font.family: "monospace"
                                    elide: Text.ElideRight
                                }
                            }
                        }
                    }
                }
            }

            // FOOTER
            Text {
                Layout.fillWidth: true
                Layout.bottomMargin: 20
                text: "AUTOSIM STUDIO  |  VIRTUAL AUTOMOTIVE ECU & NETWORK SIMULATION"
                color: "#94a3b8"
                font.pixelSize: 9
                font.letterSpacing: 1
                horizontalAlignment: Text.AlignHCenter
            }
        }
    }
}
