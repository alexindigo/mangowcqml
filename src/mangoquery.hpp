#pragma once

#include <QByteArray>
#include <QLocalSocket>
#include <QObject>
#include <QString>

#include <functional>

// One command on its own connection. mangowc answers with one line and closes.
// `done` is called exactly once, with the reply or with the reason there is
// none; it may be called before start() returns. The object then deletes itself.
class MangoQuery : public QObject {
    Q_OBJECT

public:
    using Done = std::function<void(const QString& reply, const QString& error)>;

    static void start(const QString& socketPath, const QString& command, Done done, QObject* parent);

private:
    MangoQuery(const QString& command, Done done, QObject* parent);

    void onConnected();
    void onReadyRead();
    void onErrorOccurred(QLocalSocket::LocalSocketError error);
    void onDisconnected();
    void finish(const QString& reply, const QString& error);

    QLocalSocket m_socket;
    QString m_command;
    QByteArray m_reply;
    Done m_done;
};
