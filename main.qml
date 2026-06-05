import QtQuick
import QtQuick.Controls
import QtQuick.Layouts


Window {
    width: 480
    height: 600
    visible: true
    title: "Calculator"

    Rectangle {
        id: mainRect
        anchors.fill: parent
        color: "#1A1F1E"

        ColumnLayout {
            anchors.fill: parent
            spacing: 12
            anchors.margins: Qt.platform.os === "android"? 25: 14




            // Display
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: Qt.platform.os === "android"? 350:100
                Layout.topMargin: Qt.platform.os === "android"? 30:10
                color: Qt.platform.os ==="android"? "#1A1F1E":"#242B29"
                radius: 16

                // Expression / sign line
                Text {
                    id: signText
                    anchors.top: parent.top
                    anchors.right: parent.right
                    anchors.topMargin: 14
                    anchors.rightMargin: 18
                    text: calculator.sign
                    color: "#7A9E96"
                    font.pixelSize: 18
                    font.family: "Roboto"
                    elide: Text.ElideLeft
                    width: parent.width - 36
                    horizontalAlignment: Text.AlignRight
                }

                // Main number
                Text {
                    id: displayText
                    anchors.bottom: parent.bottom
                    anchors.right: parent.right
                    anchors.bottomMargin: 16
                    anchors.rightMargin: 18
                    text: calculator.display
                    color: "#E8F0EE"
                    font.pixelSize: 44
                    font.family: "Roboto"
                    elide: Text.ElideLeft
                    width: parent.width - 36
                    horizontalAlignment: Text.AlignRight
                }
            }

            // Button grid
            GridLayout {
                columns: 5
                rowSpacing: 8
                columnSpacing: 8
                Layout.fillHeight: true
                Layout.fillWidth: true

                // Row 1: C  (  )  x^n  log
                Repeater {
                    model: [
                        { label: "C",    type: "clear"   },
                        { label: "(",    type: "paren"   },
                        { label: ")",    type: "paren"   },
                        { label: "xⁿ",  type: "fn"      },
                        { label: "ln",  type: "fn"      }
                    ]
                    CalcButton {
                        btnLabel: modelData.label
                        btnType:  modelData.type
                        onClicked: calculator.append(modelData.label)
                    }
                }

                // Row 2: √  x²  n!  %  ÷
                Repeater {
                    model: [
                        { label: "√",   type: "fn"  },
                        { label: "x²",  type: "fn"  },
                        { label: "n!",  type: "fn"  },
                        { label: "%",   type: "fn"  },
                        { label: "÷",   type: "op"  }
                    ]
                    CalcButton {
                        btnLabel: modelData.label
                        btnType:  modelData.type
                        onClicked: calculator.append(modelData.label)
                    }
                }

                // Row 3-5: digits + ops
                Repeater {
                    model: [
                        { label: "7",  type: "digit" },
                        { label: "8",  type: "digit" },
                        { label: "9",  type: "digit" },
                        { label: "×",  type: "op"    },
                        { label: "−",  type: "op"    },
                        { label: "4",  type: "digit" },
                        { label: "5",  type: "digit" },
                        { label: "6",  type: "digit" },
                        { label: "+",  type: "op"    },
                        { label: "=",  type: "eq"    },
                        { label: "1",  type: "digit" },
                        { label: "2",  type: "digit" },
                        { label: "3",  type: "digit" },
                        { label: "0",  type: "digit" },
                        { label: ".",  type: "digit" }
                    ]
                    CalcButton {
                        btnLabel: modelData.label
                        btnType:  modelData.type
                        onClicked: calculator.append(modelData.label)
                    }
                }
            }
        }
    }

    // ── Reusable button component ─────────────────────────────────────────────
    component CalcButton : Button {
        property string btnLabel: ""
        property string btnType: "digit"

        Layout.fillWidth: true
        Layout.fillHeight: true
        Layout.preferredWidth: 80
        Layout.preferredHeight: 80

        background: Rectangle {
            radius: 12
            color: {
                if (btnType === "eq")    return "#3D8C7A"
                if (btnType === "op")    return "#2E4E47"
                if (btnType === "fn")    return "#263430"
                if (btnType === "clear") return "#5C2E2E"
                if (btnType === "paren") return "#263430"
                return "#1E2826"
            }

            Rectangle {
                anchors.fill: parent
                radius: parent.radius
                color: "white"
                opacity: parent.parent.pressed ? 0.08 : (parent.parent.hovered ? 0.04 : 0)
                Behavior on opacity { NumberAnimation { duration: 80 } }
            }
        }

        contentItem: Text {
            text: btnLabel
            font.pixelSize: btnType === "fn" ? 16 : 20
            font.family: "Roboto"
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            color: {
                if (btnType === "eq")    return "#C8EDE7"
                if (btnType === "op")    return "#7FCFC0"
                if (btnType === "fn")    return "#7ABCB0"
                if (btnType === "clear") return "#F4A0A0"
                if (btnType === "paren") return "#7ABCB0"
                return "#D6E8E5"
            }
        }
    }
}

