#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <qqmlintegration.h>

// Async reply object for mangowc IPC operations
// Mirrors niriqml's NiriPendingReply pattern

class MangoPendingReply : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("MangoPendingReply is only available as a return value from IPC operations")

    Q_PROPERTY(bool isError READ isError NOTIFY finished)
    Q_PROPERTY(QString error READ error NOTIFY finished)
    Q_PROPERTY(QVariant value READ value NOTIFY finished)

public:
    explicit MangoPendingReply(QObject* parent = nullptr);

    bool isError() const { return m_isError; }
    QString error() const { return m_error; }
    QVariant value() const { return m_value; }

    // The first result counts. finished() follows from the event loop, so a
    // caller that got this object just now still hears it.
    void setError(const QString& error);
    void setValue(const QVariant& value);

    bool isFinished() const { return m_finished; }

signals:
    void finished();

private:
    bool m_isError = false;
    QString m_error;
    QVariant m_value;
    bool m_finished = false;

    void finish();
};
