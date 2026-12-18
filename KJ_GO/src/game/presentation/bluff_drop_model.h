#pragma once

#include <QAbstractListModel>
#include <QString>
#include <QVector>

namespace game {

struct RainDropView {
    int cardIndex = -1;
    int lane = 0;
    int row = 0;
    QString glyph;
    QString shown;
};

class BluffDropModel : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        GlyphRole = Qt::UserRole + 1,
        ShownRole,
        LaneRole,
        RowRole
    };

    explicit BluffDropModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void sync(const QVector<RainDropView> &drops);

private:
    QVector<RainDropView> m_drops;
};

}
