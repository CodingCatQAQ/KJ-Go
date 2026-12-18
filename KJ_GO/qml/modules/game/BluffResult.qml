import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "../../theme"

Item {
    id: root
    signal again()
    signal fresh()

    function clockText(total) {
        var minutes = Math.floor(total / 60)
        var secs = total % 60
        return minutes + ":" + (secs < 10 ? "0" : "") + secs
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.leftMargin: 48
        anchors.rightMargin: 48
        anchors.topMargin: 36
        anchors.bottomMargin: 32
        spacing: 20

        Text {
            text: bluff.perfect ? "雨都接对了" : "这一局"
            color: Theme.text
            font.family: Theme.fontDisplay
            font.pixelSize: 40
            font.bold: true
        }

        Row {
            spacing: 28
            Column {
                spacing: 4
                Text {
                    text: root.clockText(bluff.seconds)
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 28
                    font.bold: true
                }
                Text { text: "用时"; color: Theme.textMuted; font.family: Theme.fontBody; font.pixelSize: 12 }
            }
            Column {
                spacing: 4
                Text {
                    text: bluff.hits
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 28
                    font.bold: true
                }
                Text { text: "接住"; color: Theme.textMuted; font.family: Theme.fontBody; font.pixelSize: 12 }
            }
            Column {
                spacing: 4
                Text {
                    text: bluff.wrongs
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 28
                    font.bold: true
                }
                Text { text: "点错"; color: Theme.textMuted; font.family: Theme.fontBody; font.pixelSize: 12 }
            }
            Column {
                spacing: 4
                Text {
                    text: bluff.passes
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 28
                    font.bold: true
                }
                Text { text: "漏掉"; color: Theme.textMuted; font.family: Theme.fontBody; font.pixelSize: 12 }
            }
            Column {
                spacing: 4
                Text {
                    text: bluff.bestStreak
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 28
                    font.bold: true
                }
                Text { text: "最长连对"; color: Theme.textMuted; font.family: Theme.fontBody; font.pixelSize: 12 }
            }
        }

        Text {
            text: "没接对的"
            color: Theme.textMuted
            font.family: Theme.fontBody
            font.pixelSize: 11
            font.bold: true
            font.letterSpacing: 2
        }

        Text {
            visible: bluff.recap.length === 0
            text: "没有点错，也没有漏掉。"
            color: Theme.textMuted
            font.family: Theme.fontBody
            font.pixelSize: 14
        }

        Flickable {
            Layout.fillWidth: true
            Layout.fillHeight: true
            visible: bluff.recap.length > 0
            contentWidth: width
            contentHeight: recapColumn.height
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar { policy: ScrollBar.AsNeeded }

            Column {
                id: recapColumn
                width: parent.width
                spacing: 10
                Repeater {
                    model: bluff.recap
                    delegate: Row {
                        required property var modelData
                        width: recapColumn.width
                        spacing: 20
                        Text {
                            width: 160
                            text: modelData.glyph
                            color: Theme.text
                            font.family: Theme.fontDisplay
                            font.pixelSize: 18
                            elide: Text.ElideRight
                        }
                        Text {
                            width: Math.max(0, recapColumn.width - 180)
                            text: (modelData.passed ? "漏掉 · " : "点错 · ")
                                  + (modelData.truth ? modelData.gloss : ("应是 " + modelData.gloss))
                            color: Theme.textMuted
                            font.family: Theme.fontBody
                            font.pixelSize: 14
                            elide: Text.ElideRight
                        }
                    }
                }
            }
        }

        Row {
            Layout.alignment: Qt.AlignHCenter
            spacing: 12
            Rectangle {
                width: againLabel.implicitWidth + 36
                height: 40
                radius: Theme.radiusMd
                color: "transparent"
                border.width: 1
                border.color: againHover.hovered ? Theme.text : Theme.line
                Text {
                    id: againLabel
                    anchors.centerIn: parent
                    text: "再来一局"
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                }
                HoverHandler { id: againHover }
                TapHandler { onTapped: root.again() }
            }
            Rectangle {
                width: freshLabel.implicitWidth + 36
                height: 40
                radius: Theme.radiusMd
                color: "transparent"
                border.width: 1
                border.color: freshHover.hovered ? Theme.text : Theme.line
                Text {
                    id: freshLabel
                    anchors.centerIn: parent
                    text: "换一批词"
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                }
                HoverHandler { id: freshHover }
                TapHandler { onTapped: root.fresh() }
            }
        }
    }
}
