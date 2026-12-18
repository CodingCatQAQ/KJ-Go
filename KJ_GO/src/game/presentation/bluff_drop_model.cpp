#include "game/presentation/bluff_drop_model.h"

namespace game {

BluffDropModel::BluffDropModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int BluffDropModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_drops.size();
}

QVariant BluffDropModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_drops.size())
        return {};
    const RainDropView &drop = m_drops.at(index.row());
    switch (role) {
    case GlyphRole:
        return drop.glyph;
    case ShownRole:
        return drop.shown;
    case LaneRole:
        return drop.lane;
    case RowRole:
        return drop.row;
    default:
        break;
    }
    return {};
}

QHash<int, QByteArray> BluffDropModel::roleNames() const
{
    return {
        {GlyphRole, "glyph"},
        {ShownRole, "shown"},
        {LaneRole, "lane"},
        {RowRole, "row"},
    };
}

void BluffDropModel::sync(const QVector<RainDropView> &drops)
{
    bool same = drops.size() == m_drops.size();
    bool moved = false;
    for (int index = 0; same && index < drops.size(); ++index) {
        const RainDropView &next = drops.at(index);
        const RainDropView &have = m_drops.at(index);
        if (next.cardIndex != have.cardIndex || next.lane != have.lane || next.glyph != have.glyph)
            same = false;
        else if (next.row != have.row)
            moved = true;
    }
    if (!same) {
        beginResetModel();
        m_drops = drops;
        endResetModel();
        return;
    }
    if (!moved)
        return;
    m_drops = drops;
    emit dataChanged(index(0, 0), index(m_drops.size() - 1, 0), {RowRole});
}

}
