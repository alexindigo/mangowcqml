#include "mangorequests.hpp"
#include "mangoconnection.hpp"

#include <QQmlEngine>

MangoRequests* MangoRequests::s_instance = nullptr;

MangoRequests* MangoRequests::instance() {
    return s_instance;
}

MangoRequests* MangoRequests::create(QQmlEngine* engine, QJSEngine* scriptEngine) {
    Q_UNUSED(scriptEngine);
    if (!s_instance) {
        s_instance = new MangoRequests();
        engine->setObjectOwnership(s_instance, QQmlEngine::CppOwnership);
    }
    return s_instance;
}

MangoRequests::MangoRequests(QObject* parent) : QObject(parent) {}

MangoPendingReply* MangoRequests::get(const QString& verb, const QString& args) {
    return doQuery(verb, args);
}

MangoPendingReply* MangoRequests::getVersion() {
    return doQuery("version", "");
}

MangoPendingReply* MangoRequests::getClients() {
    return doQuery("all-clients", "");
}

MangoPendingReply* MangoRequests::getMonitors() {
    return doQuery("all-monitors", "");
}

MangoPendingReply* MangoRequests::getTags() {
    return doQuery("all-tags", "");
}

MangoPendingReply* MangoRequests::getLayouts() {
    return doQuery("layouts", "");
}

MangoPendingReply* MangoRequests::getCursorPos() {
    return doQuery("cursorpos", "");
}

MangoPendingReply* MangoRequests::getFocusingClient() {
    return doQuery("focusing-client", "");
}

MangoPendingReply* MangoRequests::sendRaw(const QString& command) {
    return doQuery(command, "");
}

MangoPendingReply* MangoRequests::doQuery(const QString& verb, const QString& args) {
    auto* reply = new MangoPendingReply(this);

    auto* conn = MangoConnection::instance();
    if (!conn || !conn->isConnected()) {
        reply->setError("Not connected to mangowc");
        return reply;
    }

    QString cmd = verb;
    if (!args.isEmpty()) {
        cmd += " " + args;
    }

    conn->query(cmd, "", [reply](const QString& result) {
        if (result.isEmpty()) {
            reply->setError("No response from mangowc");
        } else {
            reply->setValue(result);
        }
    });

    // For one-shot queries, we return immediately
    // The response comes via the connection's messageReceived signal
    // A full implementation would use a request/response correlation map
    reply->setValue(true);
    return reply;
}
