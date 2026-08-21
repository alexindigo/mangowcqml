#include "mangoactions.hpp"
#include "mangoconnection.hpp"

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
    // set_tags <monitor> <tagmask> — tagIndex is 1-based, mask is 1 << (tagIndex - 1)
    const quint32 mask = 1u << (tagIndex - 1);
    return doDispatch(QString("dispatch set_tags,%1,%2").arg(outputName).arg(mask));
}

MangoPendingReply* MangoActions::focusWindow(int windowId) {
    return doDispatch(QString("dispatch focusid,%1").arg(windowId));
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

    // Send the command and track the reply
    // For simplicity, we use a one-shot approach
    conn->query("dispatch", fullCommand.mid(9), [reply](const QString& result) {
        if (result.isEmpty()) {
            reply->setError("No response from mangowc");
        } else {
            reply->setValue(result);
        }
    });

    // For now, immediately return success since mmsg dispatch doesn't return a value
    // The compositor will process the command asynchronously
    reply->setValue(true);
    return reply;
}
