#include "mangopendingreply.hpp"

MangoPendingReply::MangoPendingReply(QObject* parent) : QObject(parent) {}

void MangoPendingReply::setError(const QString& error) {
    if (m_finished) return;
    m_isError = true;
    m_error = error;
    finish();
}

void MangoPendingReply::setValue(const QVariant& value) {
    if (m_finished) return;
    m_value = value;
    finish();
}

void MangoPendingReply::finish() {
    m_finished = true;
    QMetaObject::invokeMethod(this, &MangoPendingReply::finished, Qt::QueuedConnection);
}
