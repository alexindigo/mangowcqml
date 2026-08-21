import QtQuick
import Mango

Item {
    Component.onCompleted: {
        console.warn("=== Mango Smoke Test ===")
        console.warn("Connected:", MangoConnection.isConnected)
        console.warn("Socket:", MangoConnection.socketPath)
        console.warn("Window count:", MangoState.windowCount)
        console.warn("Monitor count:", MangoState.monitorCount)
        console.warn("Active output:", MangoState.activeOutputName)
        console.warn("Focused window:", MangoState.focusedWindowTitle)
        console.warn("Focused app:", MangoState.focusedWindowAppId)

        // Create models
        var windowsModel = Qt.createQmlObject('import Mango; MangoWindowsModel {}', this)
        var monitorsModel = Qt.createQmlObject('import Mango; MangoMonitorsModel {}', this)
        var tagsModel = Qt.createQmlObject('import Mango; MangoTagsModel {}', this)

        console.warn("Windows model rows:", windowsModel.rowCount())
        console.warn("Monitors model rows:", monitorsModel.rowCount())
        console.warn("Tags model rows:", tagsModel.rowCount())

        if (windowsModel.rowCount() > 0) {
            var first = windowsModel.data(windowsModel.index(0), MangoWindowsModel.TitleRole)
            console.warn("First window title:", first)
        }

        console.warn("=== Smoke Test Complete ===")
        Qt.exit(0)
    }
}
