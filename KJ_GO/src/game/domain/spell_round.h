#pragma once

#include "game/application/vocab_word.h"

#include <QRandomGenerator>
#include <QString>
#include <QStringList>
#include <QVector>

namespace game {

struct SpellTier {
    QString id;
    int prompts = 0;

    static constexpr int kMinimumWords = 4;

    bool valid() const
    {
        return id == QLatin1String("calm") || id == QLatin1String("brisk") || id == QLatin1String("rush");
    }

    static SpellTier fromId(const QString &id)
    {
        if (id == QLatin1String("calm"))
            return {QStringLiteral("calm"), 8};
        if (id == QLatin1String("brisk"))
            return {QStringLiteral("brisk"), 12};
        if (id == QLatin1String("rush"))
            return {QStringLiteral("rush"), 16};
        return {};
    }
};

struct SpellPrompt {
    QString wordId;
    QString glyph;
    QString gloss;
};

struct SpellRound {
    QVector<SpellPrompt> prompts;
};

class SpellDealer {
public:
    static SpellRound deal(const QVector<VocabWord> &usable, int prompts, QRandomGenerator &random);
    static QStringList tiles(const QString &glyph, const QVector<VocabWord> &pool, QRandomGenerator &random);
    static QStringList choices(const QString &glyph, const QVector<VocabWord> &pool, QRandomGenerator &random);
};

}
