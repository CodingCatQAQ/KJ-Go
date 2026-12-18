import QtQuick

Item {
    id: root
    property string view: "memory"
    property string setId: "ja-vocab"
    property bool running: true
    signal openVocab()

    MemoryMatchPage {
        anchors.fill: parent
        visible: root.view === "memory"
        setId: root.setId
        onOpenVocab: root.openVocab()
    }

    WhackMolePage {
        anchors.fill: parent
        visible: root.view === "whack"
        setId: root.setId
        running: root.running && root.view === "whack"
        onOpenVocab: root.openVocab()
    }

    BluffPage {
        anchors.fill: parent
        visible: root.view === "bluff"
        setId: root.setId
        running: root.running && root.view === "bluff"
        onOpenVocab: root.openVocab()
    }

    SpellPage {
        anchors.fill: parent
        visible: root.view === "spell"
        setId: root.setId
        running: root.running && root.view === "spell"
        onOpenVocab: root.openVocab()
    }
}
