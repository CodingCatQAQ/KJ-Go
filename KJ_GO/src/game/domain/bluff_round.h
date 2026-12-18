#pragma once

#include "game/application/vocab_word.h"

#include <QRandomGenerator>
#include <QString>
#include <QVector>

namespace game {

struct BluffTier {
    QString id;
    int cards = 0;
    int concurrent = 1;
    int rows = 4;
    int holdMs = 1500;
    int stepMs = 60;
    int floorMs = 1100;

    static constexpr int kMinimumWords = 4;

    bool valid() const
    {
        return id == QLatin1String("calm") || id == QLatin1String("brisk") || id == QLatin1String("rush");
    }

    static BluffTier fromId(const QString &id)
    {
        if (id == QLatin1String("calm"))
            return {QStringLiteral("calm"), 10, 1, 4, 1500, 60, 1100};
        if (id == QLatin1String("brisk"))
            return {QStringLiteral("brisk"), 14, 2, 4, 1200, 50, 900};
        if (id == QLatin1String("rush"))
            return {QStringLiteral("rush"), 18, 3, 5, 900, 40, 700};
        return {};
    }
};

struct BluffCard {
    QString wordId;
    QString glyph;
    QString gloss;
    QString shown;
    bool truth = true;
};

struct BluffRound {
    QVector<BluffCard> cards;
};

class BluffDealer {
public:
    static BluffRound deal(const QVector<VocabWord> &usable, int cards, QRandomGenerator &random);
};

}
