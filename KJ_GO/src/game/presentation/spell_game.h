#pragma once

#include "game/application/vocab_catalog.h"
#include "game/domain/spell_round.h"
#include "study/study_store.h"

#include <QElapsedTimer>
#include <QObject>
#include <QRandomGenerator>
#include <QStringList>
#include <QTimer>
#include <QVariantList>
#include <QVector>

namespace game {

class SpellGame : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString setId READ setId WRITE setSetId NOTIFY setIdChanged)
    Q_PROPERTY(QString phase READ phase NOTIFY changed)
    Q_PROPERTY(QString mode READ mode NOTIFY changed)
    Q_PROPERTY(QString promptText READ promptText NOTIFY changed)
    Q_PROPERTY(QString answer READ answer NOTIFY changed)
    Q_PROPERTY(QString built READ built NOTIFY changed)
    Q_PROPERTY(QString note READ note NOTIFY changed)
    Q_PROPERTY(int slotCount READ slotCount NOTIFY changed)
    Q_PROPERTY(int promptNumber READ promptNumber NOTIFY changed)
    Q_PROPERTY(int promptTotal READ promptTotal NOTIFY changed)
    Q_PROPERTY(int hits READ hits NOTIFY changed)
    Q_PROPERTY(int misses READ misses NOTIFY changed)
    Q_PROPERTY(int seconds READ seconds NOTIFY changed)
    Q_PROPERTY(int usableCount READ usableCount NOTIFY changed)
    Q_PROPERTY(bool between READ between NOTIFY changed)
    Q_PROPERTY(bool perfect READ perfect NOTIFY changed)
    Q_PROPERTY(QVariantList tiles READ tiles NOTIFY changed)
    Q_PROPERTY(QStringList choices READ choices NOTIFY changed)
    Q_PROPERTY(QVariantList recap READ recap NOTIFY changed)
public:
    explicit SpellGame(VocabCatalog &catalog, StudyStore &store, QObject *parent = nullptr);

    QString setId() const;
    void setSetId(const QString &setId);
    QString phase() const;
    QString mode() const;
    QString promptText() const;
    QString answer() const;
    QString built() const;
    QString note() const;
    int slotCount() const;
    int promptNumber() const;
    int promptTotal() const;
    int hits() const;
    int misses() const;
    int seconds() const;
    int usableCount() const;
    bool between() const;
    bool perfect() const;
    QVariantList tiles() const;
    QStringList choices() const;
    QVariantList recap() const;

    Q_INVOKABLE bool start(const QString &tierId);
    Q_INVOKABLE void tap(int index);
    Q_INVOKABLE void pick(int index);
    Q_INVOKABLE void again();
    Q_INVOKABLE void replay();
    Q_INVOKABLE void endRound();
    Q_INVOKABLE void setRunning(bool running);

public slots:
    void reloadPool();

signals:
    void changed();
    void setIdChanged();
    void scored(bool correct);
    void rejected();

private slots:
    void tick();

private:
    void resetRound();
    void beginRound(const SpellTier &tier, const QVector<SpellPrompt> &prompts);
    void openPrompt();
    void finishPrompt(bool correct);
    void advance();
    const SpellPrompt *current() const;
    qint64 now() const;

    VocabCatalog &m_catalog;
    StudyStore &m_store;
    QVector<VocabWord> m_usableWords;
    QVector<VocabWord> m_pool;
    QVector<SpellPrompt> m_prompts;
    QVariantList m_recap;
    SpellTier m_tier;
    QString m_setId;
    QString m_phase = QStringLiteral("setup");
    QString m_mode = QStringLiteral("build");
    QString m_built;
    QString m_note;
    QStringList m_tiles;
    QVector<bool> m_spent;
    QStringList m_choices;
    int m_index = 0;
    int m_filled = 0;
    int m_promptSlips = 0;
    int m_hits = 0;
    int m_misses = 0;
    int m_seconds = 0;
    bool m_between = false;
    bool m_running = true;
    bool m_paused = false;
    qint64 m_held = 0;
    qint64 m_pausedAt = 0;
    qint64 m_resumeAt = 0;
    QTimer m_timer;
    QElapsedTimer m_clock;
    QRandomGenerator m_random;
};

}
