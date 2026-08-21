#include "mangoconnection.hpp"

#include <QDir>
#include <QFile>
#include <QQmlEngine>
#include <QStandardPaths>

MangoConnection* MangoConnection::s_instance = nullptr;

MangoConnection* MangoConnection::instance() {
    return s_instance;
}

MangoConnection* MangoConnection::create(QQmlEngine* engine, QJSEngine* scriptEngine) {
    Q_UNUSED(scriptEngine);
    if (!s_instance) {
        s_instance = new MangoConnection();
        engine->setObjectOwnership(s_instance, QQmlEngine::CppOwnership);
    }
    return s_instance;
}

MangoConnection::MangoConnection(QObject* parent) : QObject(parent) {
    m_reconnectTimer.setSingleShot(true);
    connect(&m_reconnectTimer, &QTimer::timeout, this, &MangoConnection::connectToSocket);

    discoverSocket();
    connectToSocket();
}

MangoConnection::~MangoConnection() {
    disconnect();
}

void MangoConnection::discoverSocket() {
    // Try MANGO_INSTANCE_SIGNATURE first (contains the full path)
    const char* sig = getenv("MANGO_INSTANCE_SIGNATURE");
    if (sig && QFile::exists(QString::fromUtf8(sig))) {
        m_socketPath = QString::fromUtf8(sig);
        return;
    }

    // Fall back to glob scan: $XDG_RUNTIME_DIR/mango-*.sock
    const QString runtimeDir = QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation);
    if (runtimeDir.isEmpty()) {
        m_errorString = "XDG_RUNTIME_DIR not set";
        emit errorChanged();
        return;
    }

    QDir dir(runtimeDir);
    const QStringList sockets = dir.entryList(QStringList() << "mango-*.sock", QDir::Files | QDir::NoSymLinks, QDir::Name);
    if (!sockets.isEmpty()) {
        m_socketPath = dir.absoluteFilePath(sockets.first());
        return;
    }

    m_errorString = "No mangowc socket found";
    emit errorChanged();
}

void MangoConnection::connectToSocket() {
    if (m_socketPath.isEmpty()) {
        scheduleReconnect();
        return;
    }

    if (m_socket) {
        m_socket->disconnectFromServer();
        m_socket->deleteLater();
    }

    m_socket = new QLocalSocket(this);
    connect(m_socket, &QLocalSocket::connected, this, &MangoConnection::onSocketConnected);
    connect(m_socket, &QLocalSocket::disconnected, this, &MangoConnection::onSocketDisconnected);
    connect(m_socket, &QLocalSocket::errorOccurred, this, &MangoConnection::onSocketError);
    connect(m_socket, &QLocalSocket::readyRead, this, &MangoConnection::onSocketReadyRead);

    m_socket->connectToServer(m_socketPath);
}

void MangoConnection::disconnect() {
    m_manualDisconnect = true;
    m_reconnectTimer.stop();
    if (m_socket) {
        m_socket->disconnectFromServer();
        m_socket->deleteLater();
        m_socket = nullptr;
    }
    m_connected = false;
    emit connectionStateChanged();
}

void MangoConnection::scheduleReconnect() {
    if (m_manualDisconnect) return;
    m_reconnectTimer.start(m_reconnectDelay);
    m_reconnectDelay = qMin(m_reconnectDelay * 2, MAX_RECONNECT_DELAY);
}

void MangoConnection::onSocketConnected() {
    m_connected = true;
    m_reconnectDelay = 500;
    emit connectionStateChanged();
}

void MangoConnection::onSocketDisconnected() {
    m_connected = false;
    emit connectionStateChanged();
    scheduleReconnect();
}

void MangoConnection::onSocketError(QLocalSocket::LocalSocketError error) {
    Q_UNUSED(error);
    m_errorString = m_socket ? m_socket->errorString() : "Unknown socket error";
    emit errorChanged();
    m_connected = false;
    emit connectionStateChanged();
    scheduleReconnect();
}

void MangoConnection::onSocketReadyRead() {
    if (!m_socket) return;

    // Read all available lines
    static QByteArray buffer;
    buffer.append(m_socket->readAll());

    while (true) {
        const int newline = buffer.indexOf('\n');
        if (newline == -1) break;

        const QString line = QString::fromUtf8(buffer.left(newline));
        buffer.remove(0, newline + 1);

        if (!line.isEmpty()) {
            emit messageReceived(line);
        }
    }
}

void MangoConnection::sendCommand(const QString& command) {
    if (!m_socket || !m_connected) return;
    m_socket->write(command.toUtf8() + '\n');
    m_socket->flush();
}

void MangoConnection::query(const QString& verb, const QString& args, std::function<void(const QString&)> callback) {
    if (!m_socket || !m_connected) {
        callback(QString());
        return;
    }

    // For one-shot queries, we send the command and read the response
    // The response comes back as a JSON line
    QString cmd = verb;
    if (!args.isEmpty()) {
        cmd += " " + args;
    }

    // We need to track this query and match the response
    // For simplicity, we'll use a one-shot approach: send and read the next line
    // This is a simplified implementation — a full one would use a request/response map
    sendCommand(cmd);

    // Note: the response will come via messageReceived signal
    // The caller should connect to messageReceived to get the response
    Q_UNUSED(callback);
}

bool MangoConnection::watch(const QString& verb, const QString& args) {
    if (!m_socket || !m_connected) return false;

    QString cmd = "watch " + verb;
    if (!args.isEmpty()) {
        cmd += " " + args;
    }

    sendCommand(cmd);
    return true;
}
