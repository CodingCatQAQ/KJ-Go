#include "game/presentation/bluff_game.h"

#include "game/application/vocab_dealer.h"

#include <QVariantMap>

#include <algorithm>

namespace game {
namespace {
constexpr int kTickMs = 50;
constexpr int kLeadMs = 280;
constexpr int kSpawnGapMs = 380;
constexpr int kCatchNoteMs = 700;
constexpr int kMissNoteMs = 1100;
}

BluffGame::BluffGame(VocabCatalog &catalog, StudyStore &store, QObject *parent)
    : QObject(parent)
    , m_catalog(catalog)
    , m_store(store)
    , m_dropsModel(new BluffDropModel(this))
    , m_random(QRandomGenerator::securelySeeded())
{
    m_timer.setInterval(kTickMs);
    connect(&m_timer, &QTimer::timeout, this, &BluffGame::tick);
}

QString BluffGame::setId() const
{
    return m_setId;
}

void BluffGame::setSetId(const QString &setId)
{
    if (m_setId == setId)
        return;
    m_setId = setId;
    resetRound();
    emit setIdChanged();
    reloadPool();
}

QString BluffGame::phase() const
{
    return m_phase;
}

QString BluffGame::note() const
{
    return m_note;
}

int BluffGame::cleared() const
{
    return m_resolved;
}

int BluffGame::cardTotal() const
{
    return m_cards.size();
}

int BluffGame::laneCount() const
{
    return std::max(1, m_tier.concurrent);
}

int BluffGame::rowCount() const
{
    return std::max(1, m_tier.rows);
}

int BluffGame::streak() const
{
    return m_streak;
}

int BluffGame::bestStreak() const
{
    return m_bestStreak;
}

int BluffGame::hits() const
{
    return m_hits;
}

int BluffGame::wrongs() const
{
    return m_wrongs;
}

int BluffGame::passes() const
{
    return m_passes;
}

int BluffGame::seconds() const
{
    return m_seconds;
}

int BluffGame::usableCount() const
{
    return m_usableWords.size();
}

bool BluffGame::perfect() const
{
    return m_phase == QLatin1String("finished") && !m_cards.isEmpty() && m_wrongs == 0 && m_passes == 0;
}

BluffDropModel *BluffGame::drops() const
{
    return m_dropsModel;
}

QVariantList BluffGame::recap() const
{
    return m_recap;
}

bool BluffGame::start(const QString &tierId)
{
    const BluffTier tier = BluffTier::fromId(tierId);
    if (!tier.valid() || m_usableWords.size() < BluffTier::kMinimumWords)
        return false;
    const BluffRound round = BluffDealer::deal(m_usableWords, tier.cards, m_random);
    if (round.cards.size() != tier.cards)
        return false;
    beginRound(tier, round.cards);
    return true;
}

void BluffGame::catchDrop(int index)
{
    if (m_phase != QLatin1String("playing") || m_paused)
        return;
    if (index < 0 || index >= m_drops.size())
        return;
    const Drop drop = m_drops.at(index);
    m_drops.removeAt(index);
    settle(drop, false);
    finishIfDone();
    publish();
    emit changed();
}

void BluffGame::again()
{
    if (!m_tier.valid() || !start(m_tier.id))
        endRound();
}

void BluffGame::replay()
{
    if (m_cards.isEmpty() || !m_tier.valid())
        return;
    const QVector<BluffCard> cards = m_cards;
    beginRound(m_tier, cards);
}

void BluffGame::endRound()
{
    resetRound();
    emit changed();
}

void BluffGame::setRunning(bool running)
{
    if (m_running == running)
        return;
    m_running = running;
    if (!running) {
        if (m_phase == QLatin1String("playing") && !m_paused) {
            m_pausedAt = m_clock.elapsed();
            m_paused = true;
            m_timer.stop();
        }
        return;
    }
    if (!m_paused)
        return;
    m_held += m_clock.elapsed() - m_pausedAt;
    m_paused = false;
    if (m_phase == QLatin1String("playing"))
        m_timer.start();
}

void BluffGame::reloadPool()
{
    m_usableWords = VocabDealer::usable(m_catalog.load(m_setId));
    emit changed();
}

void BluffGame::tick()
{
    if (m_phase != QLatin1String("playing") || m_paused)
        return;

    const qint64 clock = now();
    bool dirty = false;
    const int rows = std::max(1, m_tier.rows);
    for (int row = rows - 1; row >= 0; --row) {
        for (int index = 0; index < m_drops.size(); ++index) {
            Drop &drop = m_drops[index];
            if (drop.cardIndex < 0 || drop.row != row)
                continue;
            if (clock - drop.arrived < drop.holdMs)
                continue;
            if (drop.row + 1 >= rows) {
                settle(drop, true);
                drop.cardIndex = -1;
                dirty = true;
                continue;
            }
            bool busy = false;
            for (const Drop &other : m_drops) {
                if (other.cardIndex >= 0 && other.lane == drop.lane && other.row == drop.row + 1)
                    busy = true;
            }
            if (busy)
                continue;
            drop.row += 1;
            drop.arrived = clock;
            drop.holdMs = holdForCurrentStreak();
            dirty = true;
        }
    }
    QVector<Drop> kept;
    kept.reserve(m_drops.size());
    for (const Drop &drop : m_drops) {
        if (drop.cardIndex >= 0)
            kept.append(drop);
    }
    m_drops = kept;
    if (m_phase == QLatin1String("playing"))
        spawn();
    finishIfDone();
    publish();

    const int seconds = int(clock / 1000);
    if (seconds != m_seconds) {
        m_seconds = seconds;
        dirty = true;
    }
    if (!m_note.isEmpty() && clock >= m_noteUntil) {
        m_note.clear();
        dirty = true;
    }
    if (dirty || m_phase != QLatin1String("playing"))
        emit changed();
}

void BluffGame::resetRound()
{
    m_timer.stop();
    m_cards.clear();
    m_drops.clear();
    m_recap.clear();
    m_tier = {};
    m_note.clear();
    m_spawned = 0;
    m_resolved = 0;
    m_streak = 0;
    m_bestStreak = 0;
    m_hits = 0;
    m_wrongs = 0;
    m_passes = 0;
    m_seconds = 0;
    m_paused = false;
    m_held = 0;
    m_pausedAt = 0;
    m_nextSpawn = 0;
    m_noteUntil = 0;
    m_phase = QStringLiteral("setup");
    publish();
}

void BluffGame::beginRound(const BluffTier &tier, const QVector<BluffCard> &cards)
{
    m_timer.stop();
    m_tier = tier;
    m_cards = cards;
    m_drops.clear();
    m_recap.clear();
    m_note.clear();
    m_spawned = 0;
    m_resolved = 0;
    m_streak = 0;
    m_bestStreak = 0;
    m_hits = 0;
    m_wrongs = 0;
    m_passes = 0;
    m_seconds = 0;
    m_paused = false;
    m_held = 0;
    m_noteUntil = 0;
    m_phase = QStringLiteral("playing");
    m_clock.start();
    m_nextSpawn = now() + kLeadMs;
    publish();
    if (m_running)
        m_timer.start();
    else {
        m_paused = true;
        m_pausedAt = m_clock.elapsed();
    }
    emit changed();
}

void BluffGame::spawn()
{
    if (m_spawned >= m_cards.size())
        return;
    const qint64 clock = now();
    if (clock < m_nextSpawn)
        return;

    const int lanes = std::max(1, m_tier.concurrent);
    QVector<int> open;
    open.reserve(lanes);
    for (int lane = 0; lane < lanes; ++lane) {
        bool used = false;
        for (const Drop &drop : m_drops) {
            if (drop.cardIndex >= 0 && drop.lane == lane && drop.row == 0)
                used = true;
        }
        if (!used)
            open.append(lane);
    }
    if (open.isEmpty())
        return;

    Drop drop;
    drop.cardIndex = m_spawned;
    drop.lane = open.at(m_random.bounded(int(open.size())));
    drop.row = 0;
    drop.arrived = clock;
    drop.holdMs = holdForCurrentStreak();
    m_drops.append(drop);
    m_spawned += 1;
    m_nextSpawn = clock + kSpawnGapMs;
}

void BluffGame::settle(const Drop &drop, bool fell)
{
    if (drop.cardIndex < 0 || drop.cardIndex >= m_cards.size())
        return;
    const BluffCard &card = m_cards.at(drop.cardIndex);
    m_resolved += 1;
    const qint64 clock = now();

    if (fell && card.truth) {
        m_passes += 1;
        m_streak = 0;
        m_note = QStringLiteral("漏掉了");
        m_noteUntil = clock + kMissNoteMs;
        m_recap.append(QVariantMap{
            {QStringLiteral("glyph"), card.glyph},
            {QStringLiteral("gloss"), card.gloss},
            {QStringLiteral("shown"), card.shown},
            {QStringLiteral("truth"), true},
            {QStringLiteral("passed"), true},
        });
        m_store.rate(card.wordId, false, QStringLiteral("rain"), QStringLiteral("pair"));
        emit scored(false);
        return;
    }
    if (fell) {
        m_streak += 1;
        m_bestStreak = std::max(m_bestStreak, m_streak);
        m_store.rate(card.wordId, true, QStringLiteral("rain"), QStringLiteral("pair"));
        return;
    }
    if (card.truth) {
        m_hits += 1;
        m_streak += 1;
        m_bestStreak = std::max(m_bestStreak, m_streak);
        m_note = QStringLiteral("接住了");
        m_noteUntil = clock + kCatchNoteMs;
        m_store.rate(card.wordId, true, QStringLiteral("rain"), QStringLiteral("pair"));
        emit scored(true);
        return;
    }

    m_wrongs += 1;
    m_streak = 0;
    m_note = QStringLiteral("这是假的。真正的释义是 %1").arg(card.gloss);
    m_noteUntil = clock + kMissNoteMs;
    m_recap.append(QVariantMap{
        {QStringLiteral("glyph"), card.glyph},
        {QStringLiteral("gloss"), card.gloss},
        {QStringLiteral("shown"), card.shown},
        {QStringLiteral("truth"), false},
        {QStringLiteral("passed"), false},
    });
    m_store.rate(card.wordId, false, QStringLiteral("rain"), QStringLiteral("pair"));
    emit scored(false);
}

void BluffGame::finishIfDone()
{
    if (m_phase != QLatin1String("playing"))
        return;
    if (m_spawned < m_cards.size() || !m_drops.isEmpty())
        return;
    m_phase = QStringLiteral("finished");
    m_seconds = int(now() / 1000);
    m_note.clear();
    m_timer.stop();
}

void BluffGame::publish()
{
    QVector<RainDropView> views;
    views.reserve(m_drops.size());
    for (const Drop &drop : m_drops) {
        if (drop.cardIndex < 0 || drop.cardIndex >= m_cards.size())
            continue;
        const BluffCard &card = m_cards.at(drop.cardIndex);
        RainDropView view;
        view.cardIndex = drop.cardIndex;
        view.lane = drop.lane;
        view.row = drop.row;
        view.glyph = card.glyph;
        view.shown = card.shown;
        views.append(view);
    }
    m_dropsModel->sync(views);
}

int BluffGame::holdForCurrentStreak() const
{
    return std::max(m_tier.floorMs, m_tier.holdMs - m_streak * m_tier.stepMs);
}

qint64 BluffGame::now() const
{
    if (!m_clock.isValid())
        return 0;
    return m_clock.elapsed() - m_held;
}

}
