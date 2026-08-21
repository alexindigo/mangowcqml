#include "mangostate.hpp"

#include <QQmlEngine>

MangoState* MangoState::s_instance = nullptr;

MangoState* MangoState::instance() {
    return s_instance;
}

MangoState* MangoState::create(QQmlEngine* engine, QJSEngine* scriptEngine) {
    Q_UNUSED(scriptEngine);
    if (!s_instance) {
        s_instance = new MangoState();
        engine->setObjectOwnership(s_instance, QQmlEngine::CppOwnership);
    }
    return s_instance;
}

MangoState::MangoState(QObject* parent) : QObject(parent) {
    auto* events = MangoEvents::instance();
    if (events) {
        connect(events, &MangoEvents::focusingClientChanged, this, &MangoState::onFocusingClientChanged);
        connect(events, &MangoEvents::monitorsChanged, this, &MangoState::onMonitorsChanged);
        connect(events, &MangoEvents::clientsChanged, this, &MangoState::onClientsChanged);

        // Bootstrap from cached snapshots
        onFocusingClientChanged(events->lastFocusingClientSnapshot());
        onMonitorsChanged(events->lastMonitorsSnapshot());
        onClientsChanged(events->lastClientsSnapshot());
    }
}

QString MangoState::focusedWindowTitle() const { return m_focusedWindowTitle; }
QString MangoState::focusedWindowAppId() const { return m_focusedWindowAppId; }
int MangoState::focusedWindowId() const { return m_focusedWindowId; }
QString MangoState::activeOutputName() const { return m_activeOutputName; }
int MangoState::windowCount() const { return m_windowCount; }
int MangoState::monitorCount() const { return m_monitorCount; }

void MangoState::onFocusingClientChanged(const QVariantMap& client) {
    const QString newTitle = client.value("title").toString();
    const QString newAppId = client.value("appid").toString();
    const int newId = client.value("id").toInt();

    if (newTitle != m_focusedWindowTitle || newAppId != m_focusedWindowAppId || newId != m_focusedWindowId) {
        m_focusedWindowTitle = newTitle;
        m_focusedWindowAppId = newAppId;
        m_focusedWindowId = newId;
        emit focusedWindowChanged();
    }
}

void MangoState::onMonitorsChanged(const QVariantList& monitors) {
    m_monitorCount = monitors.count();

    // Find the active monitor
    QString newActiveOutput;
    for (const auto& m : monitors) {
        const QVariantMap monitor = m.toMap();
        if (monitor.value("active").toBool()) {
            newActiveOutput = monitor.value("name").toString();
            break;
        }
    }

    if (newActiveOutput != m_activeOutputName) {
        m_activeOutputName = newActiveOutput;
        emit activeOutputChanged();
    }
    emit monitorCountChanged();
}

void MangoState::onClientsChanged(const QVariantList& clients) {
    m_windowCount = clients.count();
    emit windowCountChanged();
}
