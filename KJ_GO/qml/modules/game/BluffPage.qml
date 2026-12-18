import QtQuick
import QtQuick.Layouts
import "../../theme"

Item {
    id: root
    property string setId: "ja-vocab"
    property bool running: true
    signal openVocab()

    function clockText(total) {
        var minutes = Math.floor(total / 60)
        var secs = total % 60
        return minutes + ":" + (secs < 10 ? "0" : "") + secs
    }

    Binding {
        target: bluff
        property: "setId"
        value: root.setId
        restoreMode: Binding.RestoreNone
    }

    onRunningChanged: bluff.setRunning(running)
    Component.onCompleted: bluff.setRunning(running)

    Connections {
        target: bluff
        function onScored(correct) {
            kanaPlayer.playEffect(correct ? "whack-correct" : "whack-wrong")
        }
    }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    BluffSetup {
        anchors.fill: parent
        visible: bluff.phase === "setup"
        onOpenVocab: root.openVocab()
    }

    Item {
        anchors.fill: parent
        visible: bluff.phase === "playing"

        ColumnLayout {
            anchors.fill: parent
            anchors.leftMargin: 36
            anchors.rightMargin: 36
            anchors.topMargin: 24
            anchors.bottomMargin: 20
            spacing: 16

            RowLayout {
                Layout.fillWidth: true
                Text {
                    text: "已过 " + bluff.cleared + " / " + bluff.cardTotal
                    color: Theme.textMuted
                    font.family: Theme.fontBody
                    font.pixelSize: 12
                    font.letterSpacing: 1.4
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: "连对 " + bluff.streak
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                    font.bold: true
                }
                Item { width: 20; height: 1 }
                Text {
                    text: "接住 " + bluff.hits
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                }
                Item { width: 20; height: 1 }
                Text {
                    text: "点错 " + bluff.wrongs
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                }
                Item { width: 20; height: 1 }
                Text {
                    text: "漏掉 " + bluff.passes
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                }
                Item { width: 20; height: 1 }
                Text {
                    text: root.clockText(bluff.seconds)
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                    font.bold: true
                }
                Item { width: 28; height: 1 }
                Text {
                    text: "结束"
                    color: endHover.hovered ? Theme.text : Theme.textMuted
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                    HoverHandler { id: endHover }
                    TapHandler { onTapped: bluff.endRound() }
                }
            }

            Item {
                id: sky
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true

                Repeater {
                    model: bluff.rowCount
                    delegate: Rectangle {
                        required property int index
                        readonly property int rows: Math.max(1, bluff.rowCount)
                        y: (index + 1) * (sky.height / rows)
                        width: sky.width
                        height: 1
                        color: Theme.line
                    }
                }

                Repeater {
                    model: bluff.drops
                    delegate: Rectangle {
                        id: drop
                        required property int index
                        required property string glyph
                        required property string shown
                        required property int lane
                        required property int row

                        readonly property int lanes: Math.max(1, bluff.laneCount)
                        readonly property int rows: Math.max(1, bluff.rowCount)
                        readonly property real laneW: sky.width / lanes
                        readonly property real rowH: sky.height / rows
                        readonly property real cardW: Math.min(280, Math.max(168, laneW - 28))
                        readonly property real cardH: Math.min(132, Math.max(76, rowH - 16))

                        x: lane * laneW + (laneW - cardW) / 2
                        y: row * rowH + Math.max(0, (rowH - cardH) / 2)
                        width: cardW
                        height: cardH
                        radius: Theme.radiusXl
                        color: dropHover.hovered ? Theme.muted : Theme.surface
                        border.width: 1
                        border.color: dropHover.hovered ? Theme.text : Theme.border

                        Column {
                            anchors.fill: parent
                            anchors.leftMargin: 18
                            anchors.rightMargin: 18
                            anchors.topMargin: 16
                            spacing: 8
                            Text {
                                width: parent.width
                                text: drop.glyph
                                color: Theme.text
                                font.family: Theme.fontDisplay
                                font.pixelSize: drop.height < 110 ? 24 : (drop.glyph.length > 6 ? 26 : 32)
                                font.bold: true
                                elide: Text.ElideRight
                                horizontalAlignment: Text.AlignHCenter
                            }
                            Text {
                                width: parent.width
                                text: drop.shown
                                color: Theme.textMuted
                                font.family: Theme.fontBody
                                font.pixelSize: drop.height < 110 ? 14 : 16
                                wrapMode: Text.Wrap
                                maximumLineCount: 2
                                elide: Text.ElideRight
                                horizontalAlignment: Text.AlignHCenter
                            }
                        }

                        HoverHandler { id: dropHover }
                        TapHandler { onTapped: bluff.catchDrop(index) }
                    }
                }

                Text {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 16
                    text: bluff.note
                    color: bluff.note === "接住了" ? Theme.text : Theme.accent
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                    z: 4
                }
            }
        }
    }

    BluffResult {
        anchors.fill: parent
        visible: bluff.phase === "finished"
        onAgain: bluff.replay()
        onFresh: bluff.again()
    }
}
