import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Layouts 1.15
import "components"

Window {
    id: root

    width:      340
    height:     540
    minimumWidth:  300
    minimumHeight: 480
    visible: true
    title:   qsTr("Calculator")
    color:   "#1e1e2e"

    ColumnLayout {
        anchors {
            fill:    parent
            margins: 14
        }
        spacing: 12

        // ── Display ───────────────────────────────────────────────────────
        Display {
            Layout.fillWidth:     true
            Layout.preferredHeight: 110
            displayText: backend.display
        }

        // ── Button grid ───────────────────────────────────────────────────
        GridLayout {
            Layout.fillWidth:  true
            Layout.fillHeight: true
            columns:       4
            columnSpacing: 10
            rowSpacing:    10

            // Row 1 — utility / operator
            CalcButton { label: "C";  isAccent: true;    onClicked: backend.pressClear()           }
            CalcButton { label: "±";  isSecondary: true; onClicked: backend.pressNegate()          }
            CalcButton { label: "%";  isSecondary: true; onClicked: backend.pressPercent()         }
            CalcButton { label: "÷";  isOperator: true;  onClicked: backend.pressOperator("/")     }

            // Row 2
            CalcButton { label: "7"; onClicked: backend.pressDigit("7") }
            CalcButton { label: "8"; onClicked: backend.pressDigit("8") }
            CalcButton { label: "9"; onClicked: backend.pressDigit("9") }
            CalcButton { label: "×"; isOperator: true; onClicked: backend.pressOperator("*") }

            // Row 3
            CalcButton { label: "4"; onClicked: backend.pressDigit("4") }
            CalcButton { label: "5"; onClicked: backend.pressDigit("5") }
            CalcButton { label: "6"; onClicked: backend.pressDigit("6") }
            CalcButton { label: "−"; isOperator: true; onClicked: backend.pressOperator("-") }

            // Row 4
            CalcButton { label: "1"; onClicked: backend.pressDigit("1") }
            CalcButton { label: "2"; onClicked: backend.pressDigit("2") }
            CalcButton { label: "3"; onClicked: backend.pressDigit("3") }
            CalcButton { label: "+"; isOperator: true; onClicked: backend.pressOperator("+") }

            // Row 5 — "0" spans two columns
            CalcButton {
                label: "0"
                Layout.columnSpan: 2
                Layout.fillWidth:  true
                onClicked: backend.pressDigit("0")
            }
            CalcButton { label: "."; onClicked: backend.pressDot()     }
            CalcButton { label: "="; isEquals: true; onClicked: backend.pressEquals() }
        }
    }
}
