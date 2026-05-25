import QtQuick 2.15

// Calculator display — right-aligned number, auto-scales font size.
Rectangle {
    id: root

    property string displayText: "0"

    radius: 16
    color:  "#181825"

    Text {
        id: valueLabel

        anchors {
            right:        parent.right
            rightMargin:  20
            bottom:       parent.bottom
            bottomMargin: 16
        }

        text:       root.displayText
        font.bold:  true
        color:      root.displayText === "Error" ? "#f38ba8" : "#cdd6f4"

        font.pixelSize: {
            var len = root.displayText.length
            if (len <= 9)  return 52
            if (len <= 13) return 38
            return 26
        }
    }
}
