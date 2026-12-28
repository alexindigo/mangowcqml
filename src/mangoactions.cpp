#include "mangoactions.hpp"
#include "mangoconnection.hpp"
#include "mangojson.hpp"

#include <QPointer>
#include <QRegularExpression>
#include <QQmlEngine>

MangoActions* MangoActions::s_instance = nullptr;

MangoActions* MangoActions::instance() {
    return s_instance;
}

MangoActions* MangoActions::create(QQmlEngine* engine, QJSEngine* scriptEngine) {
    Q_UNUSED(scriptEngine);
    if (!s_instance) {
        s_instance = new MangoActions();
        engine->setObjectOwnership(s_instance, QQmlEngine::CppOwnership);
    }
    return s_instance;
}

MangoActions::MangoActions(QObject* parent) : QObject(parent) {}

MangoPendingReply* MangoActions::dispatch(const QString& command, const QStringList& args) {
    QString fullCommand = "dispatch " + command;
    if (!args.isEmpty()) {
        fullCommand += "," + args.join(",");
    }
    return doDispatch(fullCommand);
}

MangoPendingReply* MangoActions::dispatch(const QString& command, const QVariantMap& args) {
    QString fullCommand = "dispatch " + command;
    if (!args.isEmpty()) {
        QStringList parts;
        for (auto it = args.begin(); it != args.end(); ++it) {
            parts << it.value().toString();
        }
        fullCommand += "," + parts.join(",");
    }
    return doDispatch(fullCommand);
}

MangoPendingReply* MangoActions::setTag(const QString& outputName, int tagIndex) {
    // The tag is its number, from 1. The monitor is a pattern that matches
    // anywhere in a name, so DP-1 alone would also find eDP-1.
    return doDispatch(QString("dispatch viewcrossmon,%1,^%2$").arg(QString::number(tagIndex), QRegularExpression::escape(outputName)));
}

MangoPendingReply* MangoActions::focusWindow(int windowId) {
    return doDispatch(QString("dispatch focusid,client,%1").arg(windowId));
}

MangoPendingReply* MangoActions::closeWindow(int windowId) {
    return doDispatch(QString("dispatch killclient,client,%1").arg(windowId));
}

MangoPendingReply* MangoActions::spawn(const QString& command) {
    return doDispatch(QString("dispatch spawn,%1").arg(command));
}

MangoPendingReply* MangoActions::sendRaw(const QString& command) {
    return doDispatch(command);
}

MangoPendingReply* MangoActions::doDispatch(const QString& fullCommand) {
    auto* reply = new MangoPendingReply(this);

    auto* conn = MangoConnection::instance();
    if (!conn || !conn->isConnected()) {
        reply->setError("Not connected to mangowc");
        return reply;
    }

    // mangowc answers {"success":true} or {"error":"..."}
    conn->query("dispatch", fullCommand.mid(9), [reply = QPointer(reply)](const QString& response, const QString& failure) {
        if (!reply) return;
        const QString error = failure.isEmpty() ? MangoJson::errorOf(response) : failure;
        if (error.isEmpty()) {
            reply->setValue(true);
        } else {
            reply->setError(error);
        }
    });
    return reply;
}
