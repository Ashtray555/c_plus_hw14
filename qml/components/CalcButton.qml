import QtQuick 2.15
import QtQuick.Layouts 1.15

// A single calculator button.
// Appearance is controlled by four boolean flags:
//   isAccent    — red  (C)
//   isSecondary — dark-grey (±, %)
//   isOperator  — blue (÷ × − +)
//   isEquals    — green (=)
Rectangle {
    id: root

    property string label:       ""
    property bool   isAccent:    false
    property bool   isSecondary: false
    property bool   isOperator:  false
    property bool   isEquals:    false

    signal clicked()

    // Let the parent GridLayout distribute space evenly
    Layout.fillWidth:  true
    Layout.fillHeight: true

    radius: 16

    color: {
        if (isAccent)    return "#f38ba8"   // red
        if (isEquals)    return "#a6e3a1"   // green
        if (isOperator)  return "#89b4fa"   // blue
        if (isSecondary) return "#45475a"   // muted grey
        return "#313244"                    // default surface
    }

    Behavior on color { ColorAnimation { duration: 100 } }

    // Button label
    Text {
        anchors.centerIn: parent
        text:             root.label
        font.pixelSize:   26
        font.bold:        true
        color: (root.isAccent || root.isEquals || root.isOperator)
               ? "#1e1e2e"     // dark text on coloured buttons
               : "#cdd6f4"     // light text on dark buttons
    }

    // Interaction layer — shows a white ripple on press
    MouseArea {
        id: area
        anchors.fill: parent
        onClicked: root.clicked()

        Rectangle {
            anchors.fill: parent
            radius:  root.radius
            color:   "white"
            opacity: area.pressed ? 0.18 : 0.0
            Behavior on opacity { NumberAnimation { duration: 80 } }
        }
    }
}
