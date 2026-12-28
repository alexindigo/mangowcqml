// Actions and requests through the QML module, against a stand-in mangowc
// socket which records every command and answers as each test says.
#include <QJSValue>
#include <QLocalServer>
#include <QLocalSocket>
#include <QPointer>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

#include <functional>
#include <memory>

class OneShotTest : public QObject {
    Q_OBJECT

private slots:
    void initTestCase() {
        QVERIFY(m_folder.isValid());
        m_path = m_folder.filePath("mango.sock");
        listen();
        qputenv("MANGO_INSTANCE_SIGNATURE", m_path.toUtf8());
        m_engine.addImportPath(MANGO_IMPORT_PATH);
        QQmlComponent component(&m_engine);
        component.setData("import QtQml\nimport Mango\nQtObject {\n"
                          "  readonly property bool connected: MangoConnection.isConnected\n"
                          "  function run(code) { return eval(code); }\n}", QUrl());
        m_root.reset(component.create());
        QVERIFY2(m_root, qPrintable(component.errorString()));
        QTRY_VERIFY(m_root->property("connected").toBool());
    }

    void init() {
        m_commands.clear();
        m_clients.clear();
        m_answer = [](QLocalSocket* client) { say(client, "{\"success\":true}\n"); };
    }

    void actionArrivesAndSucceeds() {
        auto* reply = call("MangoActions.dispatch('killclient', ['client', '7'])");
        QSignalSpy finished(reply, SIGNAL(finished()));
        QVERIFY(!reply->property("isError").toBool());
        QTRY_COMPARE(finished.count(), 1);
        QCOMPARE(m_commands, QStringList{"dispatch killclient,client,7"});
        QCOMPARE(reply->property("value"), QVariant(true));
        QVERIFY(!reply->property("isError").toBool());
        endedOnce(finished);
    }

    // The commands as mangowc 0.17.5 to 0.19.22 read them (docs/bindings/keys.md, src/ipc/ipc.c)
    void commandText_data() {
        QTest::addColumn<QString>("code");
        QTest::addColumn<QString>("command");
        QTest::newRow("focus") << "MangoActions.focusWindow(7)" << "dispatch focusid,client,7";
        QTest::newRow("close") << "MangoActions.closeWindow(7)" << "dispatch killclient,client,7";
        QTest::newRow("tag") << "MangoActions.setTag('DP-1', 3)" << "dispatch viewcrossmon,3,^DP\\-1$";
        QTest::newRow("spawn") << "MangoActions.spawn('foot -e top')" << "dispatch spawn,foot -e top";
        QTest::newRow("no arguments") << "MangoActions.dispatch('reload_config')" << "dispatch reload_config";
        QTest::newRow("raw action") << "MangoActions.sendRaw('dispatch view,2')" << "dispatch view,2";
        QTest::newRow("version") << "MangoRequests.getVersion()" << "get version";
        QTest::newRow("clients") << "MangoRequests.getClients()" << "get all-clients";
        QTest::newRow("monitors") << "MangoRequests.getMonitors()" << "get all-monitors";
        QTest::newRow("tags") << "MangoRequests.getTags()" << "get all-tags";
        QTest::newRow("layouts") << "MangoRequests.getLayouts()" << "get layouts";
        QTest::newRow("cursor") << "MangoRequests.getCursorPos()" << "get cursorpos";
        QTest::newRow("focused") << "MangoRequests.getFocusingClient()" << "get focusing-client";
        QTest::newRow("any request") << "MangoRequests.get('monitor', 'DP-1')" << "get monitor DP-1";
        QTest::newRow("raw request") << "MangoRequests.sendRaw('get keymode')" << "get keymode";
    }

    void commandText() {
        QFETCH(QString, code);
        QFETCH(QString, command);
        call(code);
        QTRY_COMPARE(m_commands, QStringList{command});
    }

    void refusedActionSaysWhy() {
        m_answer = [](QLocalSocket* client) { say(client, "{\"error\":\"no client found\"}\n"); };
        auto* reply = call("MangoActions.closeWindow(99)");
        fails(reply, "no client found");
    }

    void longReplyInPieces() {
        const QByteArray text = "{\"clients\":[\"" + QByteArray(300000, 'x') + "\xc3\xbc\"]}";
        m_answer = [text](QLocalSocket* client) {
            // Cut inside the two bytes of the last letter
            const auto cut = text.size() - 5;
            client->write(text.left(cut));
            client->flush();
            QTimer::singleShot(50, client, [client, rest = text.mid(cut)] { say(client, rest + '\n'); });
        };
        auto* reply = call("MangoRequests.getClients()");
        QSignalSpy finished(reply, SIGNAL(finished()));
        QTRY_COMPARE(finished.count(), 1);
        QCOMPARE(reply->property("value").toString().trimmed(), QString::fromUtf8(text));
        endedOnce(finished);
    }

    void closedWithoutReply() {
        m_answer = [](QLocalSocket* client) { client->disconnectFromServer(); };
        fails(call("MangoRequests.getVersion()"), "No response from mangowc");
    }

    void closedInsideReply() {
        m_answer = [](QLocalSocket* client) { say(client, "{\"version\":\"0.1"); };
        fails(call("MangoRequests.getVersion()"), "Incomplete response from mangowc");
    }

    void severalAtOnce() {
        m_answer = [this](QLocalSocket* client) {
            say(client, "{\"answer\":\"" + m_commands.last().toUtf8() + "\"}\n");
        };
        QList<QObject*> replies;
        for (const char* verb : {"one", "two", "three"})
            replies << call(QString("MangoRequests.sendRaw('%1')").arg(verb));
        for (auto* reply : replies) QTRY_VERIFY(reply->property("value").toString().contains("answer"));
        QVERIFY(replies[0]->property("value").toString().contains("one"));
        QVERIFY(replies[1]->property("value").toString().contains("two"));
        QVERIFY(replies[2]->property("value").toString().contains("three"));
        QTRY_VERIFY(std::all_of(m_clients.begin(), m_clients.end(), [](const auto& client) { return client.isNull(); }));
    }

    void nobodyListens() {
        m_server->close();
        auto* reply = call("MangoActions.spawn('true')");
        QSignalSpy finished(reply, SIGNAL(finished()));
        QTRY_COMPARE(finished.count(), 1);
        QVERIFY(reply->property("isError").toBool());
        QVERIFY(!reply->property("error").toString().isEmpty());
        endedOnce(finished);
        listen();
    }

private:
    static void say(QLocalSocket* client, const QByteArray& text) {
        client->write(text);
        client->flush();
        client->disconnectFromServer();
    }

    void listen() {
        QLocalServer::removeServer(m_path);
        m_server = std::make_unique<QLocalServer>();
        QVERIFY(m_server->listen(m_path));
        connect(m_server.get(), &QLocalServer::newConnection, this, [this] {
            QLocalSocket* client = m_server->nextPendingConnection();
            client->setParent(this);
            m_clients << client;
            connect(client, &QLocalSocket::disconnected, client, &QObject::deleteLater);
            connect(client, &QLocalSocket::readyRead, this, [this, client] {
                if (!client->canReadLine()) return;
                m_commands << QString::fromUtf8(client->readLine()).chopped(1);
                m_answer(client);
            });
        });
    }

    QObject* call(const QString& code) {
        QVariant result;
        QMetaObject::invokeMethod(m_root.get(), "run", Q_RETURN_ARG(QVariant, result), Q_ARG(QVariant, code));
        auto* reply = result.value<QObject*>();
        if (!reply) qFatal("no reply object from %s", qPrintable(code));
        return reply;
    }

    void fails(QObject* reply, const QString& why) {
        QSignalSpy finished(reply, SIGNAL(finished()));
        QTRY_COMPARE(finished.count(), 1);
        QVERIFY(reply->property("isError").toBool());
        QCOMPARE(reply->property("error").toString(), why);
        endedOnce(finished);
    }

    // The connection's own end must not count as a second result.
    static void endedOnce(const QSignalSpy& finished) {
        QTest::qWait(50);
        QCOMPARE(finished.count(), 1);
    }

    QTemporaryDir m_folder;
    QString m_path;
    std::unique_ptr<QLocalServer> m_server;
    QStringList m_commands;
    QList<QPointer<QLocalSocket>> m_clients;
    std::function<void(QLocalSocket*)> m_answer;
    QQmlEngine m_engine;
    std::unique_ptr<QObject> m_root;
};

QTEST_GUILESS_MAIN(OneShotTest)
#include "test_one_shot.moc"
