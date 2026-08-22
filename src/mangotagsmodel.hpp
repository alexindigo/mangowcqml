#pragma once

#include <QAbstractListModel>
#include <QVariantList>
#include <qqmlintegration.h>

#include "mangoevents.hpp"
#include "mangotypes.hpp"

// QAbstractListModel for all tags (across all monitors)
class MangoTagsModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT

public:
    enum Roles {
        MonitorRole = Qt::UserRole + 1,
        TagIndexRole,
        IsActiveRole,
        IsUrgentRole,
        ClientCountRole,
        FocusedClientRole,
        TagRole,
    };
    Q_ENUM(Roles)

    explicit MangoTagsModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private slots:
    void onTagsChanged(const QVariantList& tags);

private:
    void rebuild(const QVariantList& tags);

    QList<MangoTagInfo> m_tags;
};
