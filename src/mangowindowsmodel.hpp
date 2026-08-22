#pragma once

#include <QAbstractListModel>
#include <QVariantList>
#include <qqmlintegration.h>

#include "mangoevents.hpp"
#include "mangotypes.hpp"

// QAbstractListModel for all clients (windows)
class MangoWindowsModel : public QAbstractListModel {
    Q_OBJECT
    QML_ELEMENT

public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        PidRole,
        TitleRole,
        AppIdRole,
        MonitorRole,
        TagsRole,
        IsFocusedRole,
        IsFloatingRole,
        IsFullscreenRole,
        IsMinimizedRole,
        IsUrgentRole,
        IsScratchpadRole,
        XRole,
        YRole,
        WidthRole,
        HeightRole,
        ClientRole,
    };
    Q_ENUM(Roles)

    explicit MangoWindowsModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private slots:
    void onClientsChanged(const QVariantList& clients);

private:
    void rebuild(const QVariantList& clients);

    QList<MangoClient> m_clients;
    QHash<int, int> m_idToRow;
};
