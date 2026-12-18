import QtQuick
import QtQuick.Layouts
import "../../theme"

Item {
    id: root
    property string setId: "ja-vocab"
    property bool running: true
    signal openVocab()
    property bool stung: false

    function clockText(total) {
        var minutes = Math.floor(total / 60)
        var secs = total % 60
        return minutes + ":" + (secs < 10 ? "0" : "") + secs
    }

    Binding {
        target: spell
        property: "setId"
        value: root.setId
        restoreMode: Binding.RestoreNone
    }

    onRunningChanged: spell.setRunning(running)
    Component.onCompleted: spell.setRunning(running)

    Connections {
        target: spell
        function onScored(correct) {
            if (correct)
                kanaPlayer.playEffect("whack-correct")
            else if (spell.mode === "choice")
                kanaPlayer.playEffect("spell-wrong")
            else
                kanaPlayer.playEffect("whack-wrong")
        }
        function onRejected() {
            kanaPlayer.playEffect("spell-wrong")
            root.stung = true
            stingTimer.restart()
        }
    }

    Timer {
        id: stingTimer
        interval: 180
        onTriggered: root.stung = false
    }

    Rectangle { anchors.fill: parent; color: Theme.bg }

    SpellSetup {
        anchors.fill: parent
        visible: spell.phase === "setup"
        onOpenVocab: root.openVocab()
    }

    Item {
        anchors.fill: parent
        visible: spell.phase === "playing"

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
                    text: "第 " + spell.promptNumber + " / " + spell.promptTotal + " 题"
                    color: Theme.textMuted
                    font.family: Theme.fontBody
                    font.pixelSize: 12
                    font.letterSpacing: 1.4
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: "拼对 " + spell.hits
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                }
                Item { width: 20; height: 1 }
                Text {
                    text: "失误 " + spell.misses
                    color: Theme.text
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                }
                Item { width: 20; height: 1 }
                Text {
                    text: root.clockText(spell.seconds)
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
                    TapHandler { onTapped: spell.endRound() }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 112
                radius: Theme.radiusXl
                color: Theme.surface
                border.width: 1
                border.color: root.stung ? Theme.accent : Theme.border

                Column {
                    anchors.centerIn: parent
                    width: parent.width - 48
                    spacing: 6
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "释义"
                        color: Theme.textMuted
                        font.family: Theme.fontBody
                        font.pixelSize: 11
                        font.bold: true
                        font.letterSpacing: 2
                    }
                    Text {
                        width: parent.width
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.Wrap
                        maximumLineCount: 2
                        elide: Text.ElideRight
                        text: spell.promptText
                        color: Theme.text
                        font.family: Theme.fontBody
                        font.pixelSize: 28
                        font.bold: true
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                visible: spell.mode === "build" || spell.note !== ""
                spacing: 8

                Row {
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 8
                    visible: spell.mode === "build"
                    Repeater {
                        model: spell.slotCount
                        delegate: Rectangle {
                            required property int index
                            readonly property int count: Math.max(1, spell.slotCount)
                            readonly property int slotW: Math.max(36, Math.min(64, Math.floor((560 - 8 * (count - 1)) / count)))
                            width: slotW
                            height: 64
                            radius: Theme.radiusMd
                            color: Theme.bg
                            border.width: 1
                            border.color: Theme.border
                            Text {
                                anchors.centerIn: parent
                                text: index < spell.built.length ? spell.built.charAt(index) : ""
                                color: Theme.text
                                font.family: Theme.fontDisplay
                                font.pixelSize: 28
                                font.bold: true
                            }
                        }
                    }
                }

                Text {
                    Layout.alignment: Qt.AlignHCenter
                    visible: spell.note !== ""
                    text: spell.note
                    color: Theme.accent
                    font.family: Theme.fontBody
                    font.pixelSize: 14
                }
            }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                Flow {
                    anchors.centerIn: parent
                    width: Math.min(parent.width, 640)
                    spacing: 10
                    visible: spell.mode === "build"
                    Repeater {
                        model: spell.tiles
                        delegate: Rectangle {
                            required property var modelData
                            required property int index
                            width: Math.max(72, tileLabel.implicitWidth + 28)
                            height: 64
                            radius: Theme.radiusMd
                            color: tileHover.hovered && !modelData.spent && !spell.between ? Theme.muted : Theme.surface
                            border.width: 1
                            border.color: tileHover.hovered && !modelData.spent && !spell.between ? Theme.text : Theme.border
                            opacity: modelData.spent ? 0.28 : 1
                            Text {
                                id: tileLabel
                                anchors.centerIn: parent
                                text: modelData.text
                                color: Theme.text
                                font.family: Theme.fontDisplay
                                font.pixelSize: 28
                                font.bold: true
                            }
                            HoverHandler { id: tileHover; enabled: !modelData.spent && !spell.between }
                            TapHandler {
                                enabled: !modelData.spent && !spell.between
                                onTapped: spell.tap(index)
                            }
                        }
                    }
                }

                GridLayout {
                    anchors.centerIn: parent
                    width: Math.min(parent.width, 640)
                    columns: 2
                    rowSpacing: 12
                    columnSpacing: 12
                    visible: spell.mode === "choice"
                    Repeater {
                        model: spell.choices
                        delegate: Rectangle {
                            required property var modelData
                            required property int index
                            Layout.fillWidth: true
                            Layout.preferredHeight: 88
                            radius: Theme.radiusMd
                            color: choiceHover.hovered && !spell.between ? Theme.muted : Theme.surface
                            border.width: 1
                            border.color: spell.between && modelData === spell.answer
                                         ? Theme.text
                                         : (choiceHover.hovered && !spell.between ? Theme.text : Theme.border)
                            opacity: spell.between && modelData !== spell.answer ? 0.45 : 1
                            Text {
                                anchors.centerIn: parent
                                text: modelData
                                color: Theme.text
                                font.family: Theme.fontDisplay
                                font.pixelSize: 32
                                font.bold: true
                            }
                            HoverHandler { id: choiceHover; enabled: !spell.between }
                            TapHandler {
                                enabled: !spell.between
                                onTapped: spell.pick(index)
                            }
                        }
                    }
                }
            }
        }
    }

    SpellResult {
        anchors.fill: parent
        visible: spell.phase === "finished"
        onAgain: spell.replay()
        onFresh: spell.again()
    }
}
