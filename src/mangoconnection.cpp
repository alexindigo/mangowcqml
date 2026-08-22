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
    connect(&m_reconnectTimer, &QTimer::timeout, this, [this]() {
        // Reconnect watch sockets that dropped
        for (auto it = m_watchSockets.begin(); it != m_watchSockets.end(); ++it) {
            if (it.value() && it.value()->state() == QLocalSocket::UnconnectedState) {
                it.value()->connectToServer(m_socketPath);
            }
        }
    });

    discoverSocket();

    // Establish the connection by creating a probe socket that connects
    // to the mmsg socket. This sets m_connected when the probe connects.
    if (!m_socketPath.isEmpty()) {
        auto* probe = new QLocalSocket(this);
        connect(probe, &QLocalSocket::connected, this, [this, probe]() {
            onSocketConnected(probe);
        });
        connect(probe, &QLocalSocket::disconnected, this, [this, probe]() {
            onSocketDisconnected(probe);
        });
        connect(probe, &QLocalSocket::errorOccurred, this, [this, probe](QLocalSocket::LocalSocketError error) {
            onSocketError(error, probe);
        });
        probe->connectToServer(m_socketPath);
    }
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

void MangoConnection::disconnect() {
    m_manualDisconnect = true;
    m_reconnectTimer.stop();
    for (auto it = m_watchSockets.begin(); it != m_watchSockets.end(); ++it) {
        if (it.value()) {
            it.value()->disconnectFromServer();
            it.value()->deleteLater();
        }
    }
    m_watchSockets.clear();
    m_connected = false;
    emit connectionStateChanged();
}

void MangoConnection::scheduleReconnect() {
    if (m_manualDisconnect) return;
    m_reconnectTimer.start(m_reconnectDelay);
    m_reconnectDelay = qMin(m_reconnectDelay * 2, MAX_RECONNECT_DELAY);
}

void MangoConnection::onSocketConnected(QLocalSocket* socket) {
    Q_UNUSED(socket);
    qDebug() << "MangoConnection: watch socket connected";
    m_reconnectDelay = 500;
    if (!m_connected) {
        m_connected = true;
        emit connectionStateChanged();
    }
}

void MangoConnection::onSocketDisconnected(QLocalSocket* socket) {
    Q_UNUSED(socket);
    if (m_connected) {
        m_connected = false;
        emit connectionStateChanged();
    }
    scheduleReconnect();
}

void MangoConnection::onSocketError(QLocalSocket::LocalSocketError error, QLocalSocket* socket) {
    Q_UNUSED(error);
    Q_UNUSED(socket);
    m_errorString = socket ? socket->errorString() : "Unknown socket error";
    emit errorChanged();
    if (m_connected) {
        m_connected = false;
        emit connectionStateChanged();
    }
    scheduleReconnect();
}

void MangoConnection::onSocketReadyRead(QLocalSocket* socket) {
    if (!socket) return;

    // Read all available lines from this socket
    static QMap<QLocalSocket*, QByteArray> buffers;
    QByteArray& buffer = buffers[socket];
    buffer.append(socket->readAll());

    while (true) {
        const int newline = buffer.indexOf('\n');
        if (newline == -1) break;

        const QString line = QString::fromUtf8(buffer.left(newline));
        buffer.remove(0, newline + 1);

        if (!line.isEmpty()) {
            emit messageReceived(line);
        }
    }

    if (buffer.isEmpty()) {
        buffers.remove(socket);
    }
}

void MangoConnection::sendCommand(QLocalSocket* socket, const QString& command) {
    if (!socket || !m_connected) return;
    socket->write(command.toUtf8() + '\n');
    socket->flush();
}

void MangoConnection::query(const QString& verb, const QString& args, std::function<void(const QString&)> callback) {
    // For one-shot queries, use a dedicated short-lived connection
    auto* socket = new QLocalSocket(this);
    socket->connectToServer(m_socketPath);

    connect(socket, &QLocalSocket::connected, this, [this, socket, verb, args, callback]() {
        QString cmd = verb;
        if (!args.isEmpty()) {
            cmd += " " + args;
        }
        socket->write(cmd.toUtf8() + '\n');
        socket->flush();
    });

    connect(socket, &QLocalSocket::readyRead, this, [socket, callback]() {
        const QString response = QString::fromUtf8(socket->readAll());
        callback(response);
        socket->disconnectFromServer();
        socket->deleteLater();
    });

    connect(socket, &QLocalSocket::disconnected, socket, &QLocalSocket::deleteLater);
}

bool MangoConnection::watch(const QString& verb, const QString& args) {
    if (m_socketPath.isEmpty()) {
        qWarning() << "MangoConnection::watch: no socket path";
        return false;
    }

    // Idempotent: one watch socket per verb+args key
    const QString key = verb + ":" + args;
    if (m_watchSockets.contains(key)) {
        return true;
    }

    qDebug() << "MangoConnection::watch:" << verb << args;
    // Each watch stream gets its own QLocalSocket connection (mmsg-style)
    connectWatchSocket(verb, args);
    return true;
}

void MangoConnection::connectWatchSocket(const QString& verb, const QString& args) {
    auto* socket = new QLocalSocket(this);
    const QString key = verb + ":" + args;
    m_watchSockets[key] = socket;

    connect(socket, &QLocalSocket::connected, this, [this, socket, verb, args]() {
        onSocketConnected(socket);
        // Send the watch command once connected
        QString cmd = "watch " + verb;
        if (!args.isEmpty()) {
            cmd += " " + args;
        }
        sendCommand(socket, cmd);
    });
    connect(socket, &QLocalSocket::disconnected, this, [this, socket]() {
        qDebug() << "MangoConnection: watch socket disconnected";
        onSocketDisconnected(socket);
    });
    connect(socket, &QLocalSocket::errorOccurred, this, [this, socket](QLocalSocket::LocalSocketError error) {
        qWarning() << "MangoConnection: watch socket error:" << socket->errorString();
        onSocketError(error, socket);
    });
    connect(socket, &QLocalSocket::readyRead, this, [this, socket]() {
        onSocketReadyRead(socket);
    });

    socket->connectToServer(m_socketPath);
}
