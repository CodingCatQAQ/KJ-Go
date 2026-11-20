pragma Singleton
import QtQuick

QtObject {
    property bool dark: false
    readonly property QtObject palette: dark ? darkPalette : lightPalette
    readonly property QtObject lightPalette: LightPalette {}
    readonly property QtObject darkPalette: DarkPalette {}

    readonly property color bg: palette.bg
    readonly property color surface: palette.surface
    readonly property color text: palette.text
    readonly property color textMuted: palette.textMuted
    readonly property color muted: palette.muted
    readonly property color line: palette.line
    readonly property color border: palette.border
    readonly property color primary: palette.primary
    readonly property color primaryFg: palette.primaryFg
    readonly property color accent: palette.accent
    readonly property color langKo: palette.langKo

    readonly property string fontDisplay: "Shippori Mincho"
    readonly property string fontBody: "Noto Sans SC"
    readonly property int kanaHero: 160
    readonly property int kanaCell: 30
    readonly property int title: 40
    readonly property int topBarH: 64
    readonly property int navInset: 28
    readonly property int sideBarW: 240
    readonly property int radiusSm: 4
    readonly property int radiusMd: 8
    readonly property int radiusXl: 16
    readonly property int durFlip: 420
}
