import QtQuick
import QtQuick3D
import QtQuick3D.AssetUtils

Item {
    id: root

    property bool lowBeamActive: false
    property bool leftIndicatorActive: false
    property bool rightIndicatorActive: false

    property int selectedEcuId: 2
    property bool canActive: false

    // Live vehicle state from DashboardController.
    property real vehicleSpeedKph: 0
    property real steeringAngleDeg: 0
    property int transmissionPosition: 0
    property bool simulationRunning: false

    // Original wheel nodes imported from the GLB model.
    property var wheelFrontLeft: null
    property var wheelFrontRight: null
    property var wheelRearLeft: null
    property var wheelRearRight: null
    property bool wheelNodesReady: false

    property real wheelRotationDeg: 0
    readonly property real wheelRadiusM: 0.345
    readonly property bool wheelSpinActive:
        simulationRunning &&
        (transmissionPosition === 1 || transmissionPosition === 3) &&
        vehicleSpeedKph > 0.1
    readonly property real wheelDirection:
        transmissionPosition === 1 ? -1 : 1

    signal ecuSelected(int id)

    // Live ECU list from the C++ backend (id, name, state)
    property var ecuInventory: []

    function findSceneNode(parentNode, targetName) {
        if (!parentNode || !parentNode.children)
            return null

        for (var i = 0; i < parentNode.children.length; ++i) {
            var child = parentNode.children[i]

            if (child.objectName === targetName)
                return child

            var found = findSceneNode(child, targetName)
            if (found)
                return found
        }

        return null
    }

    function dumpSceneTree(parentNode, prefix) {
        if (!parentNode || !parentNode.children)
            return

        for (var i = 0; i < parentNode.children.length; ++i) {
            var child = parentNode.children[i]
            var pos = child.position
            var rot = child.eulerRotation
            var childCount = child.children ? child.children.length : 0

            console.log("GLB OBJECT:", prefix,
                        "objectName:", child.objectName,
                        "position:", pos ? pos.x + "," + pos.y + "," + pos.z : "N/A",
                        "euler:", rot ? rot.x + "," + rot.y + "," + rot.z : "N/A",
                        "source:", child.source !== undefined ? child.source : "N/A",
                        "children:", childCount)

            dumpSceneTree(child, prefix + "  ")
        }
    }

    function findWheelNodeAtPosition(parentNode, x, y, z) {
        if (!parentNode || !parentNode.children)
            return null

        for (var i = 0; i < parentNode.children.length; ++i) {
            var child = parentNode.children[i]
            var pos = child.position

            if (pos &&
                pos.x !== undefined &&
                Math.abs(pos.x - x) < 0.002 &&
                Math.abs(pos.y - y) < 0.002 &&
                Math.abs(pos.z - z) < 0.002)
                return child

            var found = findWheelNodeAtPosition(child, x, y, z)
            if (found)
                return found
        }
        return null
    }

    function bindWheelNodes() {
        wheelFrontLeft = findWheelNodeAtPosition(vehicleLoader,  0.8, 0.34,  1.4)
        wheelFrontRight = findWheelNodeAtPosition(vehicleLoader, -0.8, 0.34,  1.4)
        wheelRearLeft = findWheelNodeAtPosition(vehicleLoader,  0.8, 0.34, -1.4)
        wheelRearRight = findWheelNodeAtPosition(vehicleLoader, -0.8, 0.34, -1.4)

        wheelNodesReady = wheelFrontLeft !== null &&
                          wheelFrontRight !== null &&
                          wheelRearLeft !== null &&
                          wheelRearRight !== null

        console.log("AutoSim wheel binding:",
                    wheelNodesReady ? "4 wheels connected by position"
                                    : "wheel nodes not found")

        if (wheelNodesReady)
            applyWheelTransforms()
    }

    function applyWheelTransforms() {
        if (!wheelNodesReady)
            return

        // All four ghost-sedan wheels share the same local axle orientation.
        // Rotate around X for rolling; steer only the front axle around Y.
        wheelFrontLeft.eulerRotation =
                Qt.vector3d(wheelRotationDeg, steeringAngleDeg, 0)
        wheelFrontRight.eulerRotation =
                Qt.vector3d(wheelRotationDeg, steeringAngleDeg, 0)
        wheelRearLeft.eulerRotation =
                Qt.vector3d(wheelRotationDeg, 0, 0)
        wheelRearRight.eulerRotation =
                Qt.vector3d(wheelRotationDeg, 0, 0)
    }

    onSteeringAngleDegChanged: applyWheelTransforms()

    function stateFor(name) {
        var info = ecuByName(name)
        if (!info || info.ecuId === 0)
            return "NOT REGISTERED"
        for (var i = 0; i < ecuInventory.length; i++)
            if (ecuInventory[i].id === info.ecuId)
                return ecuInventory[i].state
        return "UNKNOWN"
    }

    // Turn-signal blinking (driven by the left panel buttons)
    property bool blinkOn: false
    Timer {
        interval: 450
        repeat: true
        running: root.leftIndicatorActive || root.rightIndicatorActive
        onRunningChanged: root.blinkOn = running
        onTriggered: root.blinkOn = !root.blinkOn
    }

    property string selectedName: ""

    function ecuByName(name) {
        for (var i = 0; i < ecus.length; i++)
            if (ecus[i].name === name)
                return ecus[i]
        return null
    }

    function roleFor(name) {
        if (name === "LIGHTING") return "Controls headlights, indicators and exterior lighting."
        if (name === "VEHICLE INPUT") return "Reads driver inputs: pedals, switches and controls."
        if (name === "BCM") return "Body control module for cabin and body functions."
        if (name === "ABS") return "Anti-lock braking: monitors wheel speed and brake pressure."
        if (name === "RAIN SENSOR") return "Detects rain on the windshield for wiper control."
        return ""
    }

    // Orbit camera state
    property real yaw: -82
    property real pitch: -12
    property int tick: 0

    // World coordinates (metres). Front of the car is +Z.
    readonly property real trunkY: 0.30
    readonly property real trunkX: -0.55
    readonly property real trunkFront: 1.55
    readonly property real trunkRear: -1.2

    property var ecus: [
        { name: "LIGHTING", tag: "ECU 02", ecuId: 2,
          color: "#00d9a6", x:  0.45, y: 0.42, z: 0.78 },
        { name: "VEHICLE INPUT", tag: "ECU 05", ecuId: 5,
          color: "#ffad42", x: -0.45, y: 0.62, z: 0.55 },
        { name: "BCM", tag: "", ecuId: 0,
          color: "#b08cff", x:  0.00, y: 0.42, z: -0.55 },
        { name: "ABS", tag: "", ecuId: 0,
          color: "#ff6b6b", x: -0.40, y: 0.55, z: 1.40 },
        { name: "RAIN SENSOR", tag: "", ecuId: 0,
          color: "#4dd0e1", x:  0.00, y: 1.18, z: 0.30 }
    ]

    function buildSegments() {
        var s = []
        var off = 0.016
        var pal = ["#ff4d4d", "#ff9f1a", "#ffd23f", "#2ecc71", "#3ec1ff", "#8a6cff"]
        var n = 24
        var len = (trunkFront - trunkRear) / n
        for (var k = 0; k < n; k++) {
            var z0 = trunkFront - k * len
            var z1 = z0 - len
            s.push({ ax: trunkX + off, ay: trunkY, az: z0,
                     bx: trunkX + off, by: trunkY, bz: z1, color: pal[k % 6] })
            s.push({ ax: trunkX - off, ay: trunkY, az: z0,
                     bx: trunkX - off, by: trunkY, bz: z1, color: pal[(k + 3) % 6] })
        }
        for (var i = 0; i < ecus.length; i++) {
            var e = ecus[i]
            s.push({ ax: trunkX, ay: trunkY, az: e.z,
                     bx: e.x, by: trunkY, bz: e.z, color: e.color })
            s.push({ ax: e.x, ay: trunkY, az: e.z,
                     bx: e.x, by: e.y, bz: e.z, color: e.color })
        }
        return s
    }
    property var segments: buildSegments()

    property var terminators: [
        { x: trunkX, y: trunkY, z: trunkFront },
        { x: trunkX, y: trunkY, z: trunkRear }
    ]

    // Projects a 3D scene point to this item's 2D coordinates.
    function project(p) {
        var dep = yaw + pitch + camera.position.z
                  + view3d.width + view3d.height + tick
        return view3d.mapFrom3DScene(p)
    }

    Timer {
        interval: 50
        running: true
        repeat: true
        onTriggered: root.tick = root.tick + 1
    }

    // Convert road speed into wheel angular rotation.
    Timer {
        interval: 16
        running: root.wheelNodesReady
        repeat: true

        onTriggered: {
            if (!root.wheelSpinActive)
                return

            var degreesPerSecond =
                    root.vehicleSpeedKph * 180.0 /
                    (3.6 * Math.PI * root.wheelRadiusM)

            root.wheelRotationDeg =
                    (root.wheelRotationDeg +
                     root.wheelDirection * degreesPerSecond *
                     interval / 1000.0) % 360

            root.applyWheelTransforms()
        }
    }

    Rectangle {
        anchors.fill: parent
        radius: 12
        color: "#f3f7fb"
        clip: true
    }

    View3D {
        id: view3d
        anchors.fill: parent

        environment: SceneEnvironment {
            clearColor: "#f3f7fb"
            backgroundMode: SceneEnvironment.Color
        }

        camera: camera

        Node {
            id: orbit
            position: Qt.vector3d(0, 0.55, 0)
            eulerRotation: Qt.vector3d(root.pitch, root.yaw, 0)

            PerspectiveCamera {
                id: camera
                position: Qt.vector3d(0, 0, 7.5)
                fieldOfView: 40
                clipNear: 0.1
                clipFar: 1000
            }
        }

        DirectionalLight {
            eulerRotation: Qt.vector3d(-35, -35, 0)
            brightness: 1.5
            ambientColor: "#3a4656"
        }

        DirectionalLight {
            eulerRotation: Qt.vector3d(-15, 145, 0)
            brightness: 0.7
        }

        // Ground platform
        Model {
            source: "#Cube"
            position: Qt.vector3d(0, -0.08, 0)
            scale: Qt.vector3d(0.8, 0.002, 0.8)
            materials: [
                PrincipledMaterial {
                    baseColor: "#f3f7fb"
                    lighting: PrincipledMaterial.NoLighting
                    roughness: 0.85
                }
            ]
        }

        // Ghost vehicle
        Node {
            id: vehicleRoot
            RuntimeLoader {
                id: vehicleLoader
                source: vehicleModelUrl
                position: Qt.vector3d(0, 0, 0)
                scale: Qt.vector3d(1, 1, 1)

                onStatusChanged: {
                    if (status === RuntimeLoader.Success)
                        Qt.callLater(root.bindWheelNodes)
                }
            }
        }

        // ---- Vehicle lights driven by the left panel ----
        Node {
            id: vehicleLights

            // Headlights (low beam): lamp, glow and light cone
            Repeater3D {
                model: [-1, 1]
                delegate: Node {
                    required property var modelData

                    Model {
                        source: "#Cube"
                        position: Qt.vector3d(modelData * 0.68, 0.76, 2.345)
                        scale: Qt.vector3d(0.0034, 0.0011, 0.0006)
                        materials: [
                            PrincipledMaterial {
                                baseColor: root.lowBeamActive ? "#fff6c8" : "#8fa2b8"
                                lighting: PrincipledMaterial.NoLighting
                            }
                        ]
                    }

                    Model {
                        visible: root.lowBeamActive
                        source: "#Sphere"
                        position: Qt.vector3d(modelData * 0.68, 0.76, 2.36)
                        scale: Qt.vector3d(0.0026, 0.0018, 0.0018)
                        materials: [
                            PrincipledMaterial {
                                baseColor: "#fff3b0"
                                opacity: 0.35
                                lighting: PrincipledMaterial.NoLighting
                            }
                        ]
                    }

                    Model {
                        visible: root.lowBeamActive
                        source: "#Cone"
                        position: Qt.vector3d(modelData * 0.68, 0.74, 3.66)
                        eulerRotation: Qt.vector3d(-90, 0, 0)
                        scale: Qt.vector3d(0.009, 0.026, 0.006)
                        materials: [
                            PrincipledMaterial {
                                baseColor: "#fff3b0"
                                opacity: 0.14
                                lighting: PrincipledMaterial.NoLighting
                                cullMode: PrincipledMaterial.NoCulling
                            }
                        ]
                    }

                    // Tail lights follow the low beam
                    Model {
                        source: "#Cube"
                        position: Qt.vector3d(modelData * 0.68, 0.80, -2.36)
                        scale: Qt.vector3d(0.0034, 0.0011, 0.0004)
                        materials: [
                            PrincipledMaterial {
                                baseColor: root.lowBeamActive ? "#ff3b30" : "#8f4a4a"
                                lighting: PrincipledMaterial.NoLighting
                            }
                        ]
                    }
                }
            }

            // Turn signals: +X is the left side of the car
            Repeater3D {
                model: [-1, 1]
                delegate: Node {
                    id: sig
                    required property var modelData
                    property bool lit: (modelData > 0 ? root.leftIndicatorActive
                                                      : root.rightIndicatorActive)
                                       && root.blinkOn

                    Model {
                        source: "#Cube"
                        position: Qt.vector3d(modelData * 0.62, 0.64, 2.30)
                        scale: Qt.vector3d(0.0016, 0.0006, 0.0004)
                        materials: [
                            PrincipledMaterial {
                                baseColor: sig.lit ? "#ffb000" : "#6b5a3a"
                                lighting: PrincipledMaterial.NoLighting
                            }
                        ]
                    }
                    Model {
                        source: "#Cube"
                        position: Qt.vector3d(modelData * 0.68, 0.70, -2.36)
                        scale: Qt.vector3d(0.0030, 0.0005, 0.0003)
                        materials: [
                            PrincipledMaterial {
                                baseColor: sig.lit ? "#ffb000" : "#6b5a3a"
                                lighting: PrincipledMaterial.NoLighting
                            }
                        ]
                    }
                    Model {
                        visible: sig.lit
                        source: "#Sphere"
                        position: Qt.vector3d(modelData * 0.62, 0.64, 2.32)
                        scale: Qt.vector3d(0.0020, 0.0014, 0.0014)
                        materials: [
                            PrincipledMaterial {
                                baseColor: "#ffb000"
                                opacity: 0.40
                                lighting: PrincipledMaterial.NoLighting
                            }
                        ]
                    }
                    Model {
                        visible: sig.lit
                        source: "#Sphere"
                        position: Qt.vector3d(modelData * 0.68, 0.70, -2.38)
                        scale: Qt.vector3d(0.0030, 0.0012, 0.0012)
                        materials: [
                            PrincipledMaterial {
                                baseColor: "#ffb000"
                                opacity: 0.40
                                lighting: PrincipledMaterial.NoLighting
                            }
                        ]
                    }
                }
            }
        }

        // CAN harness: axis-aligned boxes between two points
        Repeater3D {
            model: root.segments
            delegate: Model {
                required property var modelData
                source: "#Cube"
                position: Qt.vector3d((modelData.ax + modelData.bx) / 2,
                                      (modelData.ay + modelData.by) / 2,
                                      (modelData.az + modelData.bz) / 2)
                scale: Qt.vector3d(
                    (Math.abs(modelData.bx - modelData.ax) + 0.02) / 100,
                    (Math.abs(modelData.by - modelData.ay) + 0.02) / 100,
                    (Math.abs(modelData.bz - modelData.az) + 0.02) / 100)
                materials: [
                    PrincipledMaterial {
                        baseColor: modelData.color
                        emissiveFactor: root.canActive
                            ? Qt.vector3d(0.6, 0.6, 0.6)
                            : Qt.vector3d(0.25, 0.25, 0.25)
                        lighting: PrincipledMaterial.NoLighting
                    }
                ]
            }
        }

        // 120 ohm terminators
        Repeater3D {
            model: root.terminators
            delegate: Model {
                required property var modelData
                source: "#Cube"
                position: Qt.vector3d(modelData.x, modelData.y, modelData.z)
                scale: Qt.vector3d(0.0006, 0.0004, 0.0006)
                materials: [
                    PrincipledMaterial {
                        baseColor: "#33414f"
                        roughness: 0.6
                    }
                ]
            }
        }

        // ECU boxes
        Repeater3D {
            model: root.ecus
            delegate: Node {
                required property var modelData
                position: Qt.vector3d(modelData.x, modelData.y, modelData.z)

                Model {
                    objectName: "ECU_" + modelData.name
                    property string ecuName: modelData.name
                    property int ecuId: modelData.ecuId
                    source: "#Cube"
                    pickable: true
                    scale: Qt.vector3d(0.0024, 0.00085, 0.0018)
                    materials: [
                        PrincipledMaterial {
                            baseColor: modelData.color
                            metalness: 0.2
                            emissiveFactor: root.selectedName === modelData.name
                                ? Qt.vector3d(0.45, 0.45, 0.45)
                                : Qt.vector3d(0, 0, 0)
                            roughness: 0.45
                        }
                    ]
                }

                // Top cover
                Model {
                    source: "#Cube"
                    position: Qt.vector3d(0, 0.038, 0)
                    scale: Qt.vector3d(0.00148, 0.00012, 0.00108)
                    materials: [
                        PrincipledMaterial {
                            baseColor: "#f2f6fa"
                            metalness: 0.3
                            roughness: 0.3
                        }
                    ]
                }

                // Connector
                Model {
                    source: "#Cube"
                    position: Qt.vector3d(0, -0.005, -0.073)
                    scale: Qt.vector3d(0.0010, 0.00042, 0.00032)
                    materials: [
                        PrincipledMaterial {
                            baseColor: "#111d2a"
                            roughness: 0.55
                        }
                    ]
                }
            }
        }
    }

    // Floating labels that follow the 3D points
    Repeater {
        model: root.ecus
        delegate: Rectangle {
            required property var modelData
            property vector3d pt: root.project(
                Qt.vector3d(modelData.x, modelData.y + 0.14, modelData.z))
            visible: pt.z > 0
            x: pt.x - width / 2
            y: pt.y - height
            width: lbl.width + 14
            height: 20
            radius: 4
            color: "#ffffff"
            opacity: 0.95
            border.width: 2
            border.color: modelData.name === root.selectedName
                          ? "#1769aa" : modelData.color
            Text {
                id: lbl
                anchors.centerIn: parent
                text: modelData.tag === ""
                      ? modelData.name : modelData.name + "  " + modelData.tag
                color: "#263b53"
                font.pixelSize: 9
                font.bold: true
            }
        }
    }

    Repeater {
        model: root.terminators
        delegate: Rectangle {
            required property var modelData
            property vector3d pt: root.project(
                Qt.vector3d(modelData.x, modelData.y + 0.08, modelData.z))
            visible: pt.z > 0
            x: pt.x - width / 2
            y: pt.y - height
            width: 46
            height: 16
            radius: 3
            color: "#ffffff"
            opacity: 0.9
            Text {
                anchors.centerIn: parent
                text: "120 \u03A9"
                color: "#52677e"
                font.pixelSize: 8
            }
        }
    }

    // Status
    Rectangle {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.margins: 14
        radius: 6
        color: "#ffffff"
        opacity: 0.92
        width: modelStatus.width + 20
        height: 30

        Text {
            id: modelStatus
            anchors.centerIn: parent
            text: vehicleLoader.status === RuntimeLoader.Success
                  ? "X-RAY VEHICLE \u2022 5 ECUs"
                  : vehicleLoader.status === RuntimeLoader.Error
                    ? "MODEL LOAD ERROR"
                    : "LOADING VEHICLE..."
            color: vehicleLoader.status === RuntimeLoader.Error
                   ? "#c0392b" : "#263b53"
            font.pixelSize: 10
            font.bold: true
        }
    }

    // Legend
    Rectangle {
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 14
        width: 170
        height: 96
        radius: 7
        color: "#ffffff"
        opacity: 0.94

        Column {
            anchors.fill: parent
            anchors.margins: 9
            spacing: 5

            Repeater {
                model: root.ecus
                delegate: Row {
                    required property var modelData
                    spacing: 7
                    Rectangle {
                        width: 10
                        height: 10
                        radius: 2
                        color: modelData.color
                    }
                    Text {
                        text: modelData.name
                        color: "#263b53"
                        font.pixelSize: 8
                        font.bold: true
                    }
                }
            }
        }
    }

    Text {
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        anchors.margins: 14
        text: vehicleLoader.status === RuntimeLoader.Error
              ? vehicleLoader.errorString
              : "CAN BUS \u2022 CAN-H / CAN-L \u2022 DRAG TO ORBIT \u2022 SCROLL TO ZOOM"
        color: "#52677e"
        font.pixelSize: 9
        wrapMode: Text.Wrap
        width: parent.width - 28
    }

    // ECU identity card (opens when an ECU box is clicked)
    Rectangle {
        id: ecuCard
        visible: root.selectedName !== ""
        property var info: root.ecuByName(root.selectedName)
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: 14
        anchors.bottomMargin: 36
        width: 230
        height: cardCol.height + 22
        radius: 8
        color: "#ffffff"
        border.width: 2
        border.color: info ? info.color : "#1769aa"
        z: 5

        Column {
            id: cardCol
            x: 11
            y: 11
            width: parent.width - 22
            spacing: 5

            Text {
                text: root.selectedName
                color: "#263b53"
                font.pixelSize: 13
                font.bold: true
            }
            Text {
                text: ecuCard.info && ecuCard.info.tag !== ""
                      ? ecuCard.info.tag : "Simulated module"
                color: "#1769aa"
                font.pixelSize: 10
                font.bold: true
            }
            Text {
                text: root.roleFor(root.selectedName)
                width: parent.width
                wrapMode: Text.Wrap
                color: "#52677e"
                font.pixelSize: 10
            }
            Text {
                text: "STATE: " + root.stateFor(root.selectedName) + "\nCAN BUS: " + (root.canActive ? "ACTIVE" : "IDLE")
                color: root.canActive ? "#00a37f" : "#8a99ab"
                font.pixelSize: 9
                font.bold: true
            }
            Text {
                text: "Click empty space to close"
                color: "#8a99ab"
                font.pixelSize: 8
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.LeftButton
        preventStealing: true

        property real previousX: 0
        property real previousY: 0

        onPressed: function(mouse) {
            previousX = mouse.x
            previousY = mouse.y
        }

        onPositionChanged: function(mouse) {
            if (!pressed)
                return
            root.yaw = root.yaw - (mouse.x - previousX) * 0.45
            root.pitch = Math.max(-70, Math.min(8,
                root.pitch + (mouse.y - previousY) * 0.25))
            previousX = mouse.x
            previousY = mouse.y
        }

        onClicked: function(mouse) {
            var result = view3d.pick(mouse.x, mouse.y)
            root.selectedName = ""
            if (result.objectHit) {
                var hit = result.objectHit
                if (hit.ecuName !== undefined) {
                    root.selectedName = hit.ecuName
                    if (hit.ecuId === 2 || hit.ecuId === 5)
                        root.ecuSelected(hit.ecuId)
                }
            }
        }

        onWheel: function(wheel) {
            camera.position.z = Math.max(3.5, Math.min(12,
                camera.position.z - wheel.angleDelta.y * 0.008))
        }
    }
}
