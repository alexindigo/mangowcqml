#pragma once

#include <QObject>
#include <QLocalSocket>
#include <QTimer>
#include <QString>
#include <QMap>
#include <QQmlEngine>
#include <qqmlintegration.h>

#include "mangoquery.hpp"

// Singleton managing the mangowc IPC socket connection
// Handles: discovery, connection, reconnect, watch stream subscriptions
// Each watch stream gets its own QLocalSocket connection (mmsg-style)
class MangoConnection : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool isConnected READ isConnected NOTIFY connectionStateChanged)
    Q_PROPERTY(QString socketPath READ socketPath NOTIFY socketPathChanged)
    Q_PROPERTY(QString errorString READ errorString NOTIFY errorChanged)

public:
    static MangoConnection* instance();
    static MangoConnection* create(QQmlEngine* engine, QJSEngine* scriptEngine);

    bool isConnected() const { return m_connected; }
    QString socketPath() const { return m_socketPath; }
    QString errorString() const { return m_errorString; }

    // Send a one-shot command on its own connection
    void query(const QString& verb, const QString& args, MangoQuery::Done done);

    // Subscribe to a watch stream on its own connection
    bool watch(const QString& verb, const QString& args);

    // Disconnect and clean up
    void disconnect();

signals:
    void connectionStateChanged();
    void socketPathChanged();
    void errorChanged();
    void messageReceived(const QString& line);  // raw JSON line from any watch socket

private slots:
    void onSocketConnected(QLocalSocket* socket);
    void onSocketDisconnected(QLocalSocket* socket);
    void onSocketError(QLocalSocket::LocalSocketError error, QLocalSocket* socket);
    void onSocketReadyRead(QLocalSocket* socket);

private:
    explicit MangoConnection(QObject* parent = nullptr);
    ~MangoConnection() override;

    void connectWatchSocket(const QString& verb, const QString& args);
    void discoverSocket();
    void scheduleReconnect();
    void sendCommand(QLocalSocket* socket, const QString& command);

    static MangoConnection* s_instance;

    // One socket per watch stream (mmsg uses separate connections per watch)
    QMap<QString, QLocalSocket*> m_watchSockets;
    QString m_socketPath;
    QString m_errorString;
    bool m_connected = false;
    bool m_manualDisconnect = false;

    QTimer m_reconnectTimer;
    int m_reconnectDelay = 500;
    static constexpr int MAX_RECONNECT_DELAY = 30000;
};
