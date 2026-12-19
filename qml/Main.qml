import QtQuick
import QtQuick.Controls
import Kaleido

ApplicationWindow {
    id: window
    width: 1000
    height: 620
    minimumWidth: 640
    minimumHeight: 400
    visible: true
    title: "Kaleido"
    color: "#10131b"

    Column {
        anchors.fill: parent
        anchors.margins: 32
        spacing: 18

        Column {
            spacing: 4
            Text {
                text: "Kaleido"
                color: "#f4f6fb"
                font.pixelSize: 28
                font.weight: Font.DemiBold
            }
            Text {
                text: audioEngine.inputAvailable
                      ? "Capturando a entrada de áudio padrão"
                      : "Aguardando entrada de áudio"
                color: audioEngine.inputAvailable ? "#72d6a0" : "#a4adbd"
                font.pixelSize: 13
            }
        }

        Rectangle {
            width: parent.width
            height: 1
            color: "#293140"
        }

        Item {
            width: parent.width
            height: parent.height - 100

            SpectrumItem {
                id: spectrum
                objectName: "spectrum"
                anchors.fill: parent
                lowColor: "#23beff"
                highColor: "#aa5aff"
                barGap: 3
            }

            Text {
                anchors.centerIn: parent
                visible: !audioEngine.inputAvailable
                text: audioEngine.errorString.length > 0
                      ? audioEngine.errorString
                      : "O espectro aparecerá quando houver sinal de áudio"
                color: "#7f899b"
                font.pixelSize: 14
            }
        }
    }

    // One lightweight GUI timer schedules scene-graph updates. DSP itself
    // remains on the dedicated audio worker thread.
    Timer {
        interval: 16
        repeat: true
        running: window.visible
        onTriggered: spectrum.requestUpdate()
    }

    Component.onDestruction: audioEngine.stop()
}
