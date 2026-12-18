#include "game/presentation/spell_game.h"

#include "game/application/vocab_dealer.h"

#include <QVariantMap>

#include <algorithm>

namespace game {
namespace {
constexpr int kTickMs = 50;
constexpr int kRightHoldMs = 480;
constexpr int kWrongHoldMs = 860;
}

SpellGame::SpellGame(VocabCatalog &catalog, StudyStore &store, QObject *parent)
    : QObject(parent)
    , m_catalog(catalog)
    , m_store(store)
    , m_random(QRandomGenerator::securelySeeded())
{
    m_timer.setInterval(kTickMs);
    connect(&m_timer, &QTimer::timeout, this, &SpellGame::tick);
}

QString SpellGame::setId() const
{
    return m_setId;
}

void SpellGame::setSetId(const QString &setId)
{
    if (m_setId == setId)
        return;
    m_setId = setId;
    resetRound();
    emit setIdChanged();
    reloadPool();
}

QString SpellGame::phase() const
{
    return m_phase;
}

QString SpellGame::mode() const
{
    return m_mode;
}

QString SpellGame::promptText() const
{
    const SpellPrompt *prompt = current();
    return prompt ? prompt->gloss : QString();
}

QString SpellGame::answer() const
{
    const SpellPrompt *prompt = current();
    return prompt ? prompt->glyph : QString();
}

QString SpellGame::built() const
{
    return m_built;
}

QString SpellGame::note() const
{
    return m_note;
}

int SpellGame::slotCount() const
{
    if (m_mode != QLatin1String("build"))
        return 0;
    const SpellPrompt *prompt = current();
    return prompt ? prompt->glyph.size() : 0;
}

int SpellGame::promptNumber() const
{
    if (m_prompts.isEmpty() || m_phase == QLatin1String("setup"))
        return 0;
    return std::min(m_index + 1, int(m_prompts.size()));
}

int SpellGame::promptTotal() const
{
    return m_prompts.size();
}

int SpellGame::hits() const
{
    return m_hits;
}

int SpellGame::misses() const
{
    return m_misses;
}

int SpellGame::seconds() const
{
    return m_seconds;
}

int SpellGame::usableCount() const
{
    return m_usableWords.size();
}

bool SpellGame::between() const
{
    return m_between;
}

bool SpellGame::perfect() const
{
    return m_phase == QLatin1String("finished") && !m_prompts.isEmpty() && m_misses == 0;
}

QVariantList SpellGame::tiles() const
{
    QVariantList list;
    list.reserve(m_tiles.size());
    for (int index = 0; index < m_tiles.size(); ++index) {
        list.append(QVariantMap{
            {QStringLiteral("text"), m_tiles.at(index)},
            {QStringLiteral("spent"), index < m_spent.size() && m_spent.at(index)},
        });
    }
    return list;
}

QStringList SpellGame::choices() const
{
    return m_choices;
}

QVariantList SpellGame::recap() const
{
    return m_recap;
}

bool SpellGame::start(const QString &tierId)
{
    const SpellTier tier = SpellTier::fromId(tierId);
    if (!tier.valid() || m_usableWords.size() < SpellTier::kMinimumWords)
        return false;
    m_pool = m_usableWords;
    const SpellRound round = SpellDealer::deal(m_usableWords, tier.prompts, m_random);
    if (round.prompts.size() != tier.prompts)
        return false;
    beginRound(tier, round.prompts);
    return true;
}

void SpellGame::tap(int index)
{
    const SpellPrompt *prompt = current();
    if (!prompt || m_phase != QLatin1String("playing") || m_paused || m_between)
        return;
    if (m_mode != QLatin1String("build") || index < 0 || index >= m_tiles.size() || index >= m_spent.size())
        return;
    if (m_spent.at(index))
        return;
    if (m_filled < 0 || m_filled >= prompt->glyph.size())
        return;

    const QString expected(prompt->glyph.at(m_filled));
    if (m_tiles.at(index) != expected) {
        m_promptSlips += 1;
        emit rejected();
        emit changed();
        return;
    }

    m_spent[index] = true;
    m_built += m_tiles.at(index);
    m_filled += 1;
    if (m_filled >= prompt->glyph.size())
        finishPrompt(m_promptSlips == 0);
    else
        emit changed();
}

void SpellGame::pick(int index)
{
    const SpellPrompt *prompt = current();
    if (!prompt || m_phase != QLatin1String("playing") || m_paused || m_between)
        return;
    if (m_mode != QLatin1String("choice") || index < 0 || index >= m_choices.size())
        return;
    finishPrompt(m_choices.at(index) == prompt->glyph);
}

void SpellGame::again()
{
    if (!m_tier.valid() || !start(m_tier.id))
        endRound();
}

void SpellGame::replay()
{
    if (m_prompts.isEmpty() || !m_tier.valid())
        return;
    const QVector<SpellPrompt> prompts = m_prompts;
    beginRound(m_tier, prompts);
}

void SpellGame::endRound()
{
    resetRound();
    emit changed();
}

void SpellGame::setRunning(bool running)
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

void SpellGame::reloadPool()
{
    m_usableWords = VocabDealer::usable(m_catalog.load(m_setId));
    emit changed();
}

void SpellGame::tick()
{
    if (m_phase != QLatin1String("playing") || m_paused)
        return;

    const qint64 clock = now();
    const int seconds = int(clock / 1000);
    if (m_between) {
        if (clock >= m_resumeAt) {
            advance();
            return;
        }
    }
    if (seconds == m_seconds)
        return;
    m_seconds = seconds;
    emit changed();
}

void SpellGame::resetRound()
{
    m_timer.stop();
    m_pool.clear();
    m_prompts.clear();
    m_recap.clear();
    m_tiles.clear();
    m_spent.clear();
    m_choices.clear();
    m_tier = {};
    m_mode = QStringLiteral("build");
    m_built.clear();
    m_note.clear();
    m_index = 0;
    m_filled = 0;
    m_promptSlips = 0;
    m_hits = 0;
    m_misses = 0;
    m_seconds = 0;
    m_between = false;
    m_paused = false;
    m_held = 0;
    m_pausedAt = 0;
    m_resumeAt = 0;
    m_phase = QStringLiteral("setup");
}

void SpellGame::beginRound(const SpellTier &tier, const QVector<SpellPrompt> &prompts)
{
    m_timer.stop();
    m_tier = tier;
    m_prompts = prompts;
    m_recap.clear();
    m_index = 0;
    m_hits = 0;
    m_misses = 0;
    m_seconds = 0;
    m_between = false;
    m_paused = false;
    m_held = 0;
    m_phase = QStringLiteral("playing");
    m_clock.start();
    openPrompt();
    if (m_running)
        m_timer.start();
    else {
        m_paused = true;
        m_pausedAt = m_clock.elapsed();
    }
    emit changed();
}

void SpellGame::openPrompt()
{
    const SpellPrompt *prompt = current();
    m_between = false;
    m_built.clear();
    m_note.clear();
    m_filled = 0;
    m_promptSlips = 0;
    m_tiles.clear();
    m_spent.clear();
    m_choices.clear();
    if (!prompt)
        return;
    if (prompt->glyph.size() <= 1) {
        m_mode = QStringLiteral("choice");
        m_choices = SpellDealer::choices(prompt->glyph, m_pool, m_random);
        return;
    }
    m_mode = QStringLiteral("build");
    m_tiles = SpellDealer::tiles(prompt->glyph, m_pool, m_random);
    m_spent = QVector<bool>(m_tiles.size(), false);
}

void SpellGame::finishPrompt(bool correct)
{
    const SpellPrompt *prompt = current();
    if (!prompt || m_between)
        return;

    if (correct) {
        m_hits += 1;
        m_note.clear();
    } else {
        m_misses += 1;
        m_note = m_mode == QLatin1String("choice")
            ? QStringLiteral("应是 %1").arg(prompt->glyph)
            : QStringLiteral("点偏了 %1 次").arg(m_promptSlips);
        m_recap.append(QVariantMap{
            {QStringLiteral("glyph"), prompt->glyph},
            {QStringLiteral("gloss"), prompt->gloss},
        });
    }
    m_between = true;
    m_resumeAt = now() + (correct ? kRightHoldMs : kWrongHoldMs);
    m_store.rate(prompt->wordId, correct, QStringLiteral("spell"), QStringLiteral("glyph"));
    emit scored(correct);
    emit changed();
}

void SpellGame::advance()
{
    m_index += 1;
    if (m_index >= m_prompts.size()) {
        m_phase = QStringLiteral("finished");
        m_between = false;
        m_seconds = int(now() / 1000);
        m_timer.stop();
        emit changed();
        return;
    }
    openPrompt();
    emit changed();
}

const SpellPrompt *SpellGame::current() const
{
    if (m_index < 0 || m_index >= m_prompts.size())
        return nullptr;
    return &m_prompts.at(m_index);
}

qint64 SpellGame::now() const
{
    return m_clock.elapsed() - m_held;
}

}
