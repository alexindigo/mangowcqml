#include "mangorequests.hpp"
#include "mangoconnection.hpp"
#include "mangojson.hpp"

#include <QPointer>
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
    return doQuery("get " + verb, args);
}

MangoPendingReply* MangoRequests::getVersion() {
    return get("version");
}

MangoPendingReply* MangoRequests::getClients() {
    return get("all-clients");
}

MangoPendingReply* MangoRequests::getMonitors() {
    return get("all-monitors");
}

MangoPendingReply* MangoRequests::getTags() {
    return get("all-tags");
}

MangoPendingReply* MangoRequests::getLayouts() {
    return get("layouts");
}

MangoPendingReply* MangoRequests::getCursorPos() {
    return get("cursorpos");
}

MangoPendingReply* MangoRequests::getFocusingClient() {
    return get("focusing-client");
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

    conn->query(verb, args, [reply = QPointer(reply)](const QString& response, const QString& failure) {
        if (!reply) return;
        const QString error = failure.isEmpty() ? MangoJson::errorOf(response) : failure;
        if (error.isEmpty()) {
            reply->setValue(response);
        } else {
            reply->setError(error);
        }
    });
    return reply;
}
