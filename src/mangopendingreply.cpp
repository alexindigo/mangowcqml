#include "mangopendingreply.hpp"

MangoPendingReply::MangoPendingReply(QObject* parent) : QObject(parent) {}

void MangoPendingReply::setError(const QString& error) {
    m_isError = true;
    m_error = error;
    finish();
}

void MangoPendingReply::setValue(const QVariant& value) {
    m_value = value;
    finish();
}

void MangoPendingReply::finish() {
    if (m_finished) return;
    m_finished = true;
    emit finished();
}
