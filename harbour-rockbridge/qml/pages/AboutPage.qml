import QtQuick 2.0
import Sailfish.Silica 1.0

Page {
    PageHeader {
        id: header
        title: 'RockBridge'
    }

    SilicaFlickable {
        anchors {
            top: header.bottom
            right: parent.right
            bottom: parent.bottom
            left: parent.left
        }
        contentHeight: content.height

        Column {
            id: content
            x: Theme.horizontalPageMargin
            width: parent.width - Theme.horizontalPageMargin * 2
            y: Theme.paddingLarge
            spacing: Theme.paddingLarge

            Label {
                text: qsTr('RockBridge registered a background service that forwards notifications from Sailfish OS to Gadgetbridge running in Android AppSupport.')
                width: parent.width
                wrapMode: Text.WordWrap
            }

            Label {
                text: qsTr('To use this feature, Android AppSupport must be installed and Bluetooth must be enabled. Pair your gadget with Gadgetbridge.')
                width: parent.width
                wrapMode: Text.WordWrap
            }

            Label {
                text: qsTr('RockBridge communicates with Gadgetbridge using the Intent API and debug actions. These must be enabled in the settings.')
                width: parent.width
                wrapMode: Text.WordWrap
            }
        }

        VerticalScrollDecorator {}
    }
}
