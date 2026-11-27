import QtQuick
import QtQuick3D

Item {
    id: root

    property bool lowBeamActive: false
    property bool leftIndicatorActive: false
    property bool rightIndicatorActive: false

    Rectangle {
        anchors.fill: parent
        color: "#eaf0f8"
        radius: 12
        clip: true
    }

    View3D {
        id: view3d
        anchors.fill: parent

        environment: SceneEnvironment {
            clearColor: "#eaf0f8"
            backgroundMode: SceneEnvironment.Color
        }

        PerspectiveCamera {
            id: camera
            position: Qt.vector3d(0, 260, -650)
            eulerRotation: Qt.vector3d(-17, 180, 0)
            clipFar: 3000
            fieldOfView: 45
        }

        camera: camera

        DirectionalLight {
            eulerRotation: Qt.vector3d(-35, -35, 0)
            brightness: 1.4
        }

        DirectionalLight {
            eulerRotation: Qt.vector3d(-15, 145, 0)
            brightness: 0.55
        }

        // Ground platform
        Model {
            source: "#Cube"
            position: Qt.vector3d(0, -8, 0)
            scale: Qt.vector3d(7, 0.12, 7)

            materials: [
                PrincipledMaterial {
                    baseColor: "#d8e1ed"
                    roughness: 0.9
                }
            ]
        }

        // Vehicle body
        Node {
            id: vehicle

            // Main chassis
            Model {
                source: "#Cube"
                position: Qt.vector3d(0, 58, 0)
                scale: Qt.vector3d(2.05, 0.48, 4.2)

                materials: [
                    PrincipledMaterial {
                        baseColor: "#1769aa"
                        metalness: 0.65
                        roughness: 0.28
                    }
                ]
            }

            // Upper cabin
            Model {
                source: "#Cube"
                position: Qt.vector3d(0, 105, 15)
                scale: Qt.vector3d(1.48, 0.65, 2.15)

                materials: [
                    PrincipledMaterial {
                        baseColor: "#23547b"
                        metalness: 0.45
                        roughness: 0.3
                    }
                ]
            }

            // Front windshield
            Model {
                source: "#Cube"
                position: Qt.vector3d(0, 119, -72)
                scale: Qt.vector3d(1.35, 0.48, 0.035)
                eulerRotation.x: -18

                materials: [
                    PrincipledMaterial {
                        baseColor: "#8fc4df"
                        metalness: 0.25
                        roughness: 0.15
                    }
                ]
            }

            // Rear windshield
            Model {
                source: "#Cube"
                position: Qt.vector3d(0, 119, 101)
                scale: Qt.vector3d(1.35, 0.45, 0.035)
                eulerRotation.x: 18

                materials: [
                    PrincipledMaterial {
                        baseColor: "#8fc4df"
                        metalness: 0.25
                        roughness: 0.15
                    }
                ]
            }

            // Four wheels
            Repeater3D {
                model: 4

                delegate: Model {
                    required property int index

                    source: "#Cylinder"

                    position: Qt.vector3d(
                        index % 2 === 0 ? -105 : 105,
                        34,
                        index < 2 ? -125 : 125
                    )

                    scale: Qt.vector3d(0.68, 0.32, 0.68)
                    eulerRotation.z: 90

                    materials: [
                        PrincipledMaterial {
                            baseColor: "#202936"
                            roughness: 0.95
                        }
                    ]
                }
            }

            // Front grille
            Model {
                source: "#Cube"
                position: Qt.vector3d(0, 48, -211)
                scale: Qt.vector3d(0.8, 0.25, 0.035)

                materials: [
                    PrincipledMaterial {
                        baseColor: "#17212d"
                        metalness: 0.4
                    }
                ]
            }

            // Left headlight
            Model {
                source: "#Cube"
                position: Qt.vector3d(-72, 65, -211)
                scale: Qt.vector3d(0.38, 0.15, 0.055)

                materials: [
                    PrincipledMaterial {
                        baseColor: root.lowBeamActive
                                   ? "#fff2a6" : "#8997a7"
                        emissiveFactor: root.lowBeamActive
                                        ? Qt.vector3d(1.0, 0.75, 0.25)
                                        : Qt.vector3d(0, 0, 0)
                    }
                ]
            }

            // Right headlight
            Model {
                source: "#Cube"
                position: Qt.vector3d(72, 65, -211)
                scale: Qt.vector3d(0.38, 0.15, 0.055)

                materials: [
                    PrincipledMaterial {
                        baseColor: root.lowBeamActive
                                   ? "#fff2a6" : "#8997a7"
                        emissiveFactor: root.lowBeamActive
                                        ? Qt.vector3d(1.0, 0.75, 0.25)
                                        : Qt.vector3d(0, 0, 0)
                    }
                ]
            }

            // Left front indicator
            Model {
                source: "#Cube"
                position: Qt.vector3d(-91, 62, -211)
                scale: Qt.vector3d(0.13, 0.13, 0.06)

                materials: [
                    PrincipledMaterial {
                        baseColor: root.leftIndicatorActive
                                   ? "#ff9d00" : "#765b36"
                        emissiveFactor: root.leftIndicatorActive
                                        ? Qt.vector3d(1, 0.35, 0)
                                        : Qt.vector3d(0, 0, 0)
                    }
                ]
            }

            // Right front indicator
            Model {
                source: "#Cube"
                position: Qt.vector3d(91, 62, -211)
                scale: Qt.vector3d(0.13, 0.13, 0.06)

                materials: [
                    PrincipledMaterial {
                        baseColor: root.rightIndicatorActive
                                   ? "#ff9d00" : "#765b36"
                        emissiveFactor: root.rightIndicatorActive
                                        ? Qt.vector3d(1, 0.35, 0)
                                        : Qt.vector3d(0, 0, 0)
                    }
                ]
            }

            // Rear lights
            Model {
                source: "#Cube"
                position: Qt.vector3d(-76, 62, 211)
                scale: Qt.vector3d(0.36, 0.17, 0.055)

                materials: [
                    PrincipledMaterial {
                        baseColor: "#d72638"
                        emissiveFactor: Qt.vector3d(0.35, 0.015, 0.015)
                    }
                ]
            }

            Model {
                source: "#Cube"
                position: Qt.vector3d(76, 62, 211)
                scale: Qt.vector3d(0.36, 0.17, 0.055)

                materials: [
                    PrincipledMaterial {
                        baseColor: "#d72638"
                        emissiveFactor: Qt.vector3d(0.35, 0.015, 0.015)
                    }
                ]
            }
        }
    }

    // Mouse drag rotates the camera; wheel zooms.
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

            camera.eulerRotation.y += (mouse.x - previousX) * 0.45
            camera.eulerRotation.x = Math.max(
                -65,
                Math.min(5, camera.eulerRotation.x
                         + (mouse.y - previousY) * 0.25)
            )

            previousX = mouse.x
            previousY = mouse.y
        }

        onWheel: function(wheel) {
            camera.position.z = Math.max(
                -950,
                Math.min(-350, camera.position.z + wheel.angleDelta.y * 0.35)
            )
        }
    }

    Text {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.margins: 16
        text: "3D VEHICLE MODEL"
        color: "#263b53"
        font.pixelSize: 11
        font.bold: true
        z: 2
    }

    Text {
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 14
        text: "DRAG TO ROTATE  •  SCROLL TO ZOOM"
        color: "#52677e"
        font.pixelSize: 9
        font.bold: true
        z: 2
    }
}
