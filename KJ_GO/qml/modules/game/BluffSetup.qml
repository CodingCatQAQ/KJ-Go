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
            text: "词雨"
            color: Theme.text
            font.family: Theme.fontDisplay
            font.pixelSize: Theme.title
            font.bold: true
        }
        Text {
            width: 420
            wrapMode: Text.WordWrap
            text: "单词和释义绑在一张牌上，停在一行里给你读。时间到了才落到下一行。点中配对正确的那张。假的让它一行行走到底。点到假的，或让真的漏出最后一行，连对就断。"
            color: Theme.textMuted
            font.family: Theme.fontBody
            font.pixelSize: 14
            lineHeight: 1.5
        }
        Text {
            text: "现在有 " + bluff.usableCount + " 个词可以上场。"
            color: Theme.textMuted
            font.family: Theme.fontBody
            font.pixelSize: 13
        }

        Column {
            width: 420
            spacing: 12
            MemoryTierButton {
                title: "从容"
                caption: "10 张 · 一道 · 4 行 · 每行停 1.5 秒"
                needCount: 4
                poolCount: bluff.usableCount
                onPicked: bluff.start("calm")
            }
            MemoryTierButton {
                title: "紧凑"
                caption: "14 张 · 两道 · 4 行 · 每行停 1.2 秒"
                needCount: 4
                poolCount: bluff.usableCount
                onPicked: bluff.start("brisk")
            }
            MemoryTierButton {
                title: "急促"
                caption: "18 张 · 三道 · 5 行 · 每行停 0.9 秒"
                needCount: 4
                poolCount: bluff.usableCount
                onPicked: bluff.start("rush")
            }
        }

        Rectangle {
            visible: bluff.usableCount < 4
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
