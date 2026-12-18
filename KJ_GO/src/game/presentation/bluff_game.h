#pragma once

#include "game/application/vocab_catalog.h"
#include "game/domain/bluff_round.h"
#include "game/presentation/bluff_drop_model.h"
#include "study/study_store.h"

#include <QElapsedTimer>
#include <QObject>
#include <QRandomGenerator>
#include <QTimer>
#include <QVariantList>

namespace game {

class BluffGame : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString setId READ setId WRITE setSetId NOTIFY setIdChanged)
    Q_PROPERTY(QString phase READ phase NOTIFY changed)
    Q_PROPERTY(QString note READ note NOTIFY changed)
    Q_PROPERTY(int cleared READ cleared NOTIFY changed)
    Q_PROPERTY(int cardTotal READ cardTotal NOTIFY changed)
    Q_PROPERTY(int laneCount READ laneCount NOTIFY changed)
    Q_PROPERTY(int rowCount READ rowCount NOTIFY changed)
    Q_PROPERTY(int streak READ streak NOTIFY changed)
    Q_PROPERTY(int bestStreak READ bestStreak NOTIFY changed)
    Q_PROPERTY(int hits READ hits NOTIFY changed)
    Q_PROPERTY(int wrongs READ wrongs NOTIFY changed)
    Q_PROPERTY(int passes READ passes NOTIFY changed)
    Q_PROPERTY(int seconds READ seconds NOTIFY changed)
    Q_PROPERTY(int usableCount READ usableCount NOTIFY changed)
    Q_PROPERTY(bool perfect READ perfect NOTIFY changed)
    Q_PROPERTY(BluffDropModel *drops READ drops CONSTANT)
    Q_PROPERTY(QVariantList recap READ recap NOTIFY changed)
public:
    explicit BluffGame(VocabCatalog &catalog, StudyStore &store, QObject *parent = nullptr);

    QString setId() const;
    void setSetId(const QString &setId);
    QString phase() const;
    QString note() const;
    int cleared() const;
    int cardTotal() const;
    int laneCount() const;
    int rowCount() const;
    int streak() const;
    int bestStreak() const;
    int hits() const;
    int wrongs() const;
    int passes() const;
    int seconds() const;
    int usableCount() const;
    bool perfect() const;
    BluffDropModel *drops() const;
    QVariantList recap() const;

    Q_INVOKABLE bool start(const QString &tierId);
    Q_INVOKABLE void catchDrop(int index);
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

private slots:
    void tick();

private:
    struct Drop {
        int cardIndex = -1;
        int lane = 0;
        int row = 0;
        qint64 arrived = 0;
        int holdMs = 1;
    };

    void resetRound();
    void beginRound(const BluffTier &tier, const QVector<BluffCard> &cards);
    void spawn();
    void settle(const Drop &drop, bool fell);
    void finishIfDone();
    void publish();
    int holdForCurrentStreak() const;
    qint64 now() const;

    VocabCatalog &m_catalog;
    StudyStore &m_store;
    BluffDropModel *m_dropsModel;
    QVector<VocabWord> m_usableWords;
    QVector<BluffCard> m_cards;
    QVector<Drop> m_drops;
    QVariantList m_recap;
    BluffTier m_tier;
    QString m_setId;
    QString m_phase = QStringLiteral("setup");
    QString m_note;
    int m_spawned = 0;
    int m_resolved = 0;
    int m_streak = 0;
    int m_bestStreak = 0;
    int m_hits = 0;
    int m_wrongs = 0;
    int m_passes = 0;
    int m_seconds = 0;
    bool m_running = true;
    bool m_paused = false;
    qint64 m_held = 0;
    qint64 m_pausedAt = 0;
    qint64 m_nextSpawn = 0;
    qint64 m_noteUntil = 0;
    QTimer m_timer;
    QElapsedTimer m_clock;
    QRandomGenerator m_random;
};

}
