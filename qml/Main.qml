import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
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

    FileDialog {
        id: audioPicker
        title: "Selecionar música"
        fileMode: FileDialog.OpenFile
        nameFilters: [
            "Arquivos de áudio (*.mp3 *.wav *.flac *.ogg *.m4a *.aac)",
            "Todos os arquivos (*)"
        ]
        onAccepted: audioEngine.loadFile(selectedFile)
    }

    Column {
        anchors.fill: parent
        anchors.margins: 32
        spacing: 18

        RowLayout {
            width: parent.width
            spacing: 16

            Column {
                spacing: 4
                Text {
                    text: "Kaleido"
                    color: "#f4f6fb"
                    font.pixelSize: 28
                    font.weight: Font.DemiBold
                }
                Text {
                    text: audioEngine.sourceName.length > 0
                          ? audioEngine.sourceName
                          : "Selecione uma música para visualizar o espectro"
                    color: "#a4adbd"
                    font.pixelSize: 13
                    elide: Text.ElideRight
                }
            }

            Item { Layout.fillWidth: true }

            Button {
                text: "Abrir música"
                onClicked: audioPicker.open()
            }
            Button {
                text: audioEngine.playing ? "Pausar" : "Reproduzir"
                enabled: audioEngine.sourceName.length > 0
                onClicked: audioEngine.playing ? audioEngine.pause() : audioEngine.play()
            }
        }

        Rectangle {
            width: parent.width
            height: 1
            color: "#293140"
        }

        Item {
            width: parent.width
            height: parent.height - 160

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
                visible: audioEngine.sourceName.length === 0
                text: audioEngine.errorString.length > 0
                      ? audioEngine.errorString
                      : "O espectro aparecerá durante a reprodução"
                color: "#7f899b"
                font.pixelSize: 14
            }
        }

        Row {
            width: parent.width
            spacing: 12
            Text {
                text: "Volume"
                color: "#a4adbd"
                anchors.verticalCenter: parent.verticalCenter
            }
            Slider {
                width: 180
                from: 0
                to: 1
                value: audioEngine.volume
                onMoved: audioEngine.setVolume(value)
            }
            Item { width: 1; height: 1 }
            Text {
                text: audioEngine.errorString
                color: "#ff8585"
                font.pixelSize: 12
                elide: Text.ElideRight
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }

    // A single lightweight timer schedules frames. DSP stays on its worker thread.
    Timer {
        interval: 16
        repeat: true
        running: window.visible && audioEngine.playing
        onTriggered: spectrum.requestUpdate()
    }

    Component.onDestruction: audioEngine.stop()
}
