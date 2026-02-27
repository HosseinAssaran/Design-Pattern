// main.qml
import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 300
    height: 200
    title: "No Command Pattern"
    background: Rectangle {
        color: "lightblue"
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
                onClicked: light.turnOn()    // Directly call receiver
            }
            Button {
                text: "Turn OFF"
                onClicked: light.turnOff()   // Directly call receiver
            }
        }
    }
}
