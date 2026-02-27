// main.qml
import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 300
    height: 200
    title: "Command Pattern QML"
    background: Rectangle {
        color: "lightsteelblue"
    }

    Column {
        anchors.centerIn: parent
        spacing: 20

        Text {
            text: light.status
            font.pointSize: 16
        }

        Row {
            spacing: 10
            Button {
                text: "Turn ON"
                onClicked: turnOnCmd.execute()
            }
            Button {
                text: "Turn OFF"
                onClicked: turnOffCmd.execute()
            }
        }
    }
}
