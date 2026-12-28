#include "mangoquery.hpp"

#include <utility>

void MangoQuery::start(const QString& socketPath, const QString& command, Done done, QObject* parent) {
    auto* query = new MangoQuery(command, std::move(done), parent);
    // A local socket connects, or fails, inside this call.
    query->m_socket.connectToServer(socketPath);
}

MangoQuery::MangoQuery(const QString& command, Done done, QObject* parent)
    : QObject(parent), m_command(command), m_done(std::move(done)) {
    connect(&m_socket, &QLocalSocket::connected, this, &MangoQuery::onConnected);
    connect(&m_socket, &QLocalSocket::readyRead, this, &MangoQuery::onReadyRead);
    connect(&m_socket, &QLocalSocket::errorOccurred, this, &MangoQuery::onErrorOccurred);
    connect(&m_socket, &QLocalSocket::disconnected, this, &MangoQuery::onDisconnected);
}

void MangoQuery::onConnected() {
    m_socket.write(m_command.toUtf8() + '\n');
    m_socket.flush();
}

void MangoQuery::onReadyRead() {
    m_reply += m_socket.readAll();
    const auto end = m_reply.indexOf('\n');
    if (end != -1) finish(QString::fromUtf8(m_reply.left(end)), QString());
}

void MangoQuery::onErrorOccurred(QLocalSocket::LocalSocketError error) {
    if (error == QLocalSocket::PeerClosedError) {
        onDisconnected();
    } else {
        finish(QString(), m_socket.errorString());
    }
}

void MangoQuery::onDisconnected() {
    if (!m_done) return;
    onReadyRead();
    finish(QString(), m_reply.isEmpty() ? QStringLiteral("No response from mangowc")
                                        : QStringLiteral("Incomplete response from mangowc"));
}

void MangoQuery::finish(const QString& reply, const QString& error) {
    if (!m_done) return;
    const auto done = std::exchange(m_done, nullptr);
    m_socket.abort();
    deleteLater();
    done(reply, error);
}
