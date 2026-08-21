#include "mangoevents.hpp"
#include "mangoconnection.hpp"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QQmlEngine>

MangoEvents* MangoEvents::s_instance = nullptr;

MangoEvents* MangoEvents::instance() {
    return s_instance;
}

MangoEvents* MangoEvents::create(QQmlEngine* engine, QJSEngine* scriptEngine) {
    Q_UNUSED(scriptEngine);
    if (!s_instance) {
        s_instance = new MangoEvents();
        engine->setObjectOwnership(s_instance, QQmlEngine::CppOwnership);
    }
    return s_instance;
}

MangoEvents::MangoEvents(QObject* parent) : QObject(parent) {
    // Connect to the connection's message signal
    connect(MangoConnection::instance(), &MangoConnection::messageReceived,
            this, &MangoEvents::onMessageReceived);

    // Subscribe to watch streams when connection is established
    connect(MangoConnection::instance(), &MangoConnection::connectionStateChanged,
            this, [this]() {
                if (MangoConnection::instance()->isConnected()) {
                    subscribeWatchStreams();
                }
            });
}

MangoEvents::~MangoEvents() = default;

void MangoEvents::subscribeWatchStreams() {
    auto* conn = MangoConnection::instance();
    if (!conn || !conn->isConnected()) return;

    conn->watch("all-clients", "");
    conn->watch("all-monitors", "");
    conn->watch("all-tags", "");
    conn->watch("focusing-client", "");
    conn->watch("keymode", "");
    conn->watch("keyboardlayout", "");
}

void MangoEvents::onMessageReceived(const QString& line) {
    if (line.isEmpty()) return;
    dispatchEvent(line);
}

void MangoEvents::dispatchEvent(const QString& line) {
    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson(line.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError) {
        emit rawEvent("parse_error", line);
        return;
    }

    if (!doc.isObject()) {
        emit rawEvent("invalid", line);
        return;
    }

    const QJsonObject obj = doc.object();

    // Determine event type from the JSON structure
    // mangowc watch streams send full state blobs
    // The blob type is determined by the top-level keys

    if (obj.contains("all_clients")) {
        handleClients(obj["all_clients"].toVariant());
    } else if (obj.contains("all_monitors")) {
        handleMonitors(obj["all_monitors"].toVariant());
    } else if (obj.contains("all_tags")) {
        handleTags(obj["all_tags"].toVariant());
    } else if (obj.contains("client")) {
        handleFocusingClient(obj["client"].toVariant());
    } else if (obj.contains("keymode")) {
        handleKeymode(obj["keymode"].toVariant());
    } else if (obj.contains("keyboardlayout")) {
        handleKeyboardLayout(obj["keyboardlayout"].toVariant());
    } else {
        emit rawEvent("unknown", obj.toVariantMap());
    }
}

void MangoEvents::handleClients(const QVariant& payload) {
    const QVariantList clients = payload.toList();
    m_lastClients = clients;
    emit clientsChanged(clients);
    emit rawEvent("clients", payload);
}

void MangoEvents::handleMonitors(const QVariant& payload) {
    const QVariantList monitors = payload.toList();
    m_lastMonitors = monitors;
    emit monitorsChanged(monitors);
    emit rawEvent("monitors", payload);
}

void MangoEvents::handleTags(const QVariant& payload) {
    const QVariantList tags = payload.toList();
    m_lastTags = tags;
    emit tagsChanged(tags);
    emit rawEvent("tags", payload);
}

void MangoEvents::handleFocusingClient(const QVariant& payload) {
    const QVariantMap client = payload.toMap();
    m_lastFocusingClient = client;
    emit focusingClientChanged(client);
    emit rawEvent("focusing_client", payload);
}

void MangoEvents::handleKeymode(const QVariant& payload) {
    const QString keymode = payload.toString();
    m_lastKeymode = keymode;
    emit keymodeChanged(keymode);
    emit rawEvent("keymode", payload);
}

void MangoEvents::handleKeyboardLayout(const QVariant& payload) {
    const QString layout = payload.toString();
    m_lastKeyboardLayout = layout;
    emit keyboardLayoutChanged(layout);
    emit rawEvent("keyboardlayout", payload);
}
