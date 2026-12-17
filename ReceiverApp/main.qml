import QtQuick
import QtQuick.Controls

ApplicationWindow {
    id: window
    visible: true
    width: 1180
    height: 760
    minimumWidth: 900
    minimumHeight: 600
    title: "CameraTelemetryUDP · Laptop 1 Receiver"
    color: "#111923"

    Rectangle {
        id: header
        anchors { top: parent.top; left: parent.left; right: parent.right }
        height: 54
        color: "#1c2937"
        Label { anchors { left: parent.left; verticalCenter: parent.verticalCenter; leftMargin: 18 }
            text: "CAMERA TELEMETRY  /  RECEIVER"; color: "#eef5fc"; font.bold: true; font.pixelSize: 17 }
        Label { anchors { right: parent.right; verticalCenter: parent.verticalCenter; rightMargin: 18 }
            text: "UDP 5004  ·  5005"; color: "#90a8be"; font.pixelSize: 13 }
    }

    Row {
        anchors { top: header.bottom; left: parent.left; right: parent.right; bottom: parent.bottom; margins: 18; bottomMargin: 34 }
        spacing: 16

        Rectangle {
            width: parent.width * 0.66; height: parent.height
            radius: 8; color: "#1a2531"; border.color: "#2c3d4d"
            Column {
                anchors.fill: parent; anchors.margins: 14; spacing: 10
                Row {
                    width: parent.width
                    spacing: 8
                    Label { text: "LIVE CAMERA"; color: "#cbd8e4"; font.bold: true; font.pixelSize: 14; anchors.verticalCenter: parent.verticalCenter }
                    Button { text: "Start"; enabled: !receiver.cameraRunning; onClicked: receiver.startCamera() }
                    Button { text: receiver.cameraPaused ? "Resume" : "Pause"; enabled: receiver.cameraRunning; onClicked: receiver.toggleCameraPause() }
                    Button { text: "Stop"; enabled: receiver.cameraRunning; onClicked: receiver.stopCamera() }
                }
                Image {
                    width: parent.width; height: parent.height - 78
                    fillMode: Image.PreserveAspectFit
                    source: receiver.cameraSource
                    cache: false
                    asynchronous: true
                }
                Label { width: parent.width; text: receiver.cameraStatus; color: "#a8d8ff"; wrapMode: Text.Wrap }
            }
        }

        Column {
            width: parent.width * 0.34 - 16; height: parent.height; spacing: 14
            Rectangle {
                width: parent.width; height: parent.height * 0.48
                radius: 8; color: "#1a2531"; border.color: "#2c3d4d"
                Column {
                    anchors.fill: parent; anchors.margins: 14; spacing: 10
                    Label { text: "GPS TELEMETRY"; color: "#cbd8e4"; font.bold: true; font.pixelSize: 14 }
                    Label { width: parent.width; text: receiver.gpsStatus; color: receiver.gpsStatus.startsWith("CONNECTED") ? "#70d6a1" : "#f0be69"; wrapMode: Text.Wrap }
                    Label { width: parent.width; text: receiver.gpsDetails; color: "#e2eaf1"; font.family: "monospace"; lineHeight: 1.15; wrapMode: Text.Wrap }
                }
            }
            Rectangle {
                width: parent.width; height: parent.height * 0.48
                radius: 8; color: "#1a2531"; border.color: "#2c3d4d"
                Column {
                    anchors.fill: parent; anchors.margins: 14; spacing: 9
                    Label { text: "MOTOR LINK · SIMULATION ONLY"; color: "#cbd8e4"; font.bold: true; font.pixelSize: 14 }
                    Label { width: parent.width; text: receiver.motorStatus; color: "#f0be69"; wrapMode: Text.Wrap }
                    Label { width: parent.width; text: "Last ACK: " + receiver.lastAck; color: "#d2dde7"; wrapMode: Text.Wrap }
                    Label { text: "Commands are sent only after an explicit button press. Laptop 2 simulation never drives physical hardware."; color: "#90a8be"; wrapMode: Text.Wrap }
                    Row {
                        spacing: 6
                        Button { text: "Left"; enabled: receiver.motorCommandsEnabled; onClicked: receiver.requestMotorCommand(1, 50) }
                        Button { text: "Right"; enabled: receiver.motorCommandsEnabled; onClicked: receiver.requestMotorCommand(2, 50) }
                        Button { text: "Stop"; enabled: receiver.motorCommandsEnabled; onClicked: receiver.requestMotorCommand(0, 0) }
                    }
                }
            }
        }
    }

    Rectangle {
        anchors { left: parent.left; right: parent.right; bottom: parent.bottom }
        height: 28; color: "#3b2528"; visible: receiver.lastError !== "No errors"
        Label { anchors { fill: parent; leftMargin: 12; rightMargin: 12 } text: "ERROR · " + receiver.lastError; color: "#ffd0d0"; elide: Text.ElideRight; verticalAlignment: Text.AlignVCenter }
    }
}
