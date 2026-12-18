#include "game/domain/bluff_round.h"

#include <algorithm>

namespace game {
namespace {

QVector<VocabWord> sequenceOf(const QVector<VocabWord> &usable, int count, QRandomGenerator &random)
{
    QVector<VocabWord> fresh;
    QVector<VocabWord> known;
    for (const VocabWord &word : usable) {
        if (word.mastered)
            known.append(word);
        else
            fresh.append(word);
    }
    std::shuffle(fresh.begin(), fresh.end(), random);
    std::shuffle(known.begin(), known.end(), random);

    QVector<VocabWord> ordered;
    ordered.reserve(usable.size());
    ordered += fresh;
    ordered += known;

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

int donorIndex(const QVector<VocabWord> &sequence, int self, QRandomGenerator &random)
{
    QVector<int> fits;
    fits.reserve(sequence.size());
    for (int index = 0; index < sequence.size(); ++index) {
        if (index == self)
            continue;
        if (sequence.at(index).id == sequence.at(self).id)
            continue;
        if (sequence.at(index).gloss == sequence.at(self).gloss)
            continue;
        fits.append(index);
    }
    if (fits.isEmpty())
        return -1;
    return fits.at(random.bounded(int(fits.size())));
}

}

BluffRound BluffDealer::deal(const QVector<VocabWord> &usable, int cards, QRandomGenerator &random)
{
    BluffRound round;
    if (cards <= 0 || usable.size() < BluffTier::kMinimumWords)
        return round;

    const QVector<VocabWord> sequence = sequenceOf(usable, cards, random);
    if (sequence.size() != cards)
        return round;

    QVector<int> order;
    order.reserve(cards);
    for (int index = 0; index < cards; ++index)
        order.append(index);
    std::shuffle(order.begin(), order.end(), random);

    QVector<bool> truth(cards, true);
    const int lieCount = cards / 2;
    for (int index = 0; index < lieCount; ++index)
        truth[order.at(index)] = false;

    round.cards.reserve(cards);
    for (int index = 0; index < cards; ++index) {
        const VocabWord &word = sequence.at(index);
        BluffCard card;
        card.wordId = word.id;
        card.glyph = word.glyph;
        card.gloss = word.gloss;
        card.shown = word.gloss;
        card.truth = truth.at(index);
        if (!card.truth) {
            const int donor = donorIndex(sequence, index, random);
            if (donor < 0)
                card.truth = true;
            else
                card.shown = sequence.at(donor).gloss;
        }
        round.cards.append(card);
    }
    return round;
}

}
