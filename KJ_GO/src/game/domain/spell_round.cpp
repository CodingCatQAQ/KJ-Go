#include "game/domain/spell_round.h"

#include <QSet>

#include <algorithm>

namespace game {
namespace {

QVector<VocabWord> sequenceOf(const QVector<VocabWord> &usable, int count, QRandomGenerator &random)
{
    QVector<VocabWord> fresh;
    QVector<VocabWord> known;
    for (const VocabWord &word : usable) {
        if (word.glyph.trimmed().isEmpty())
            continue;
        if (word.mastered)
            known.append(word);
        else
            fresh.append(word);
    }
    std::shuffle(fresh.begin(), fresh.end(), random);
    std::shuffle(known.begin(), known.end(), random);

    QVector<VocabWord> ordered;
    ordered.reserve(fresh.size() + known.size());
    ordered += fresh;
    ordered += known;
    if (ordered.size() < SpellTier::kMinimumWords)
        return {};

    QVector<VocabWord> sequence;
    sequence.reserve(count);
    int guard = 0;
    while (sequence.size() < count && guard < count * 4) {
        ++guard;
        QVector<VocabWord> pass = ordered;
        std::shuffle(pass.begin(), pass.end(), random);
        for (const VocabWord &word : pass) {
            if (sequence.size() >= count)
                break;
            if (!sequence.isEmpty() && sequence.last().id == word.id)
                continue;
            sequence.append(word);
        }
    }
    if (sequence.size() != count)
        sequence.clear();
    return sequence;
}

QStringList characters(const QString &glyph)
{
    QStringList out;
    out.reserve(glyph.size());
    for (const QChar &ch : glyph)
        out.append(QString(ch));
    return out;
}

}

SpellRound SpellDealer::deal(const QVector<VocabWord> &usable, int prompts, QRandomGenerator &random)
{
    SpellRound round;
    if (prompts <= 0)
        return round;
    const QVector<VocabWord> sequence = sequenceOf(usable, prompts, random);
    if (sequence.size() != prompts)
        return round;
    round.prompts.reserve(prompts);
    for (const VocabWord &word : sequence)
        round.prompts.append(SpellPrompt{word.id, word.glyph, word.gloss});
    return round;
}

QStringList SpellDealer::tiles(const QString &glyph, const QVector<VocabWord> &pool, QRandomGenerator &random)
{
    QStringList tiles = characters(glyph);
    if (tiles.isEmpty())
        return tiles;

    QSet<QString> own;
    for (const QString &text : tiles)
        own.insert(text);

    QStringList extras;
    for (const VocabWord &word : pool) {
        for (const QChar &ch : word.glyph) {
            const QString text(ch);
            if (own.contains(text) || extras.contains(text))
                continue;
            extras.append(text);
        }
    }
    if (!extras.isEmpty()) {
        std::shuffle(extras.begin(), extras.end(), random);
        const int wanted = tiles.size() >= 4 ? 4 : 3;
        const int take = std::min(wanted, int(extras.size()));
        for (int index = 0; index < take; ++index)
            tiles.append(extras.at(index));
    }

    const QString solved = tiles.join(QString());
    std::shuffle(tiles.begin(), tiles.end(), random);
    for (int attempt = 0; attempt < 6 && tiles.join(QString()) == solved; ++attempt)
        std::shuffle(tiles.begin(), tiles.end(), random);
    return tiles;
}

QStringList SpellDealer::choices(const QString &glyph, const QVector<VocabWord> &pool, QRandomGenerator &random)
{
    QStringList options;
    QSet<QString> seen;
    if (!glyph.isEmpty()) {
        options.append(glyph);
        seen.insert(glyph);
    }

    QVector<VocabWord> others = pool;
    std::shuffle(others.begin(), others.end(), random);
    for (const VocabWord &word : others) {
        if (options.size() >= 4)
            break;
        for (const QChar &ch : word.glyph) {
            const QString text(ch);
            if (seen.contains(text))
                continue;
            options.append(text);
            seen.insert(text);
            break;
        }
    }
    for (const VocabWord &word : others) {
        if (options.size() >= 4)
            break;
        if (word.glyph.isEmpty() || seen.contains(word.glyph))
            continue;
        options.append(word.glyph);
        seen.insert(word.glyph);
    }
    std::shuffle(options.begin(), options.end(), random);
    return options;
}

}
