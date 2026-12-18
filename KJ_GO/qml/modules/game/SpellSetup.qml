import QtQuick
import "../../theme"

Item {
    id: root
    signal openVocab()

    Column {
        anchors.centerIn: parent
        spacing: 28
        width: 420

        Text {
            text: "拼词"
            color: Theme.text
            font.family: Theme.fontDisplay
            font.pixelSize: Theme.title
            font.bold: true
        }
        Text {
            width: 420
            wrapMode: Text.WordWrap
            text: "上面只留释义。两个字以上的词会拆开，再混进三个别的词里的字；四个字及以上混进四个。按顺序点回去。只有一个字的词，从候选里点中它。点错也能继续把词拼完，但这题算失误。"
            color: Theme.textMuted
            font.family: Theme.fontBody
            font.pixelSize: 14
            lineHeight: 1.5
        }
        Text {
            text: "现在有 " + spell.usableCount + " 个词可以上场。"
            color: Theme.textMuted
            font.family: Theme.fontBody
            font.pixelSize: 13
        }

        Column {
            width: 420
            spacing: 12
            MemoryTierButton {
                title: "从容"
                caption: "8 题"
                needCount: 4
                poolCount: spell.usableCount
                onPicked: spell.start("calm")
            }
            MemoryTierButton {
                title: "紧凑"
                caption: "12 题"
                needCount: 4
                poolCount: spell.usableCount
                onPicked: spell.start("brisk")
            }
            MemoryTierButton {
                title: "急促"
                caption: "16 题"
                needCount: 4
                poolCount: spell.usableCount
                onPicked: spell.start("rush")
            }
        }

        Rectangle {
            visible: spell.usableCount < 4
            width: addLabel.implicitWidth + 36
            height: 40
            radius: Theme.radiusMd
            color: "transparent"
            border.width: 1
            border.color: addHover.hovered ? Theme.text : Theme.line
            Text {
                id: addLabel
                anchors.centerIn: parent
                text: "去添加词汇"
                color: Theme.text
                font.family: Theme.fontBody
                font.pixelSize: 14
            }
            HoverHandler { id: addHover }
            TapHandler { onTapped: root.openVocab() }
        }
    }
}
