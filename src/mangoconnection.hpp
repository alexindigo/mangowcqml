#pragma once

#include <QObject>
#include <QLocalSocket>
#include <QTimer>
#include <QString>
#include <QQmlEngine>
#include <qqmlintegration.h>

// Singleton managing the mangowc IPC socket connection
// Handles: discovery, connection, reconnect, watch stream subscriptions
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

    // Send a one-shot query (get verb) with a callback
    void query(const QString& verb, const QString& args, std::function<void(const QString&)> callback);

    // Subscribe to a watch stream
    bool watch(const QString& verb, const QString& args);

    // Disconnect and clean up
    void disconnect();

signals:
    void connectionStateChanged();
    void socketPathChanged();
    void errorChanged();
    void messageReceived(const QString& line);  // raw JSON line from the socket

private slots:
    void onSocketConnected();
    void onSocketDisconnected();
    void onSocketError(QLocalSocket::LocalSocketError error);
    void onSocketReadyRead();

private:
    explicit MangoConnection(QObject* parent = nullptr);
    ~MangoConnection() override;

    void connectToSocket();
    void discoverSocket();
    void scheduleReconnect();
    void sendCommand(const QString& command);

    static MangoConnection* s_instance;

    QLocalSocket* m_socket = nullptr;
    QString m_socketPath;
    QString m_errorString;
    bool m_connected = false;
    bool m_manualDisconnect = false;

    QTimer m_reconnectTimer;
    int m_reconnectDelay = 500;
    static constexpr int MAX_RECONNECT_DELAY = 30000;
};
