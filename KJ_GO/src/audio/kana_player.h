#pragma once

#include <QObject>
#include <QUrl>

class QAudioOutput;
class QMediaPlayer;

class KanaPlayer : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool playing READ isPlaying NOTIFY playingChanged)
public:
    explicit KanaPlayer(QObject *parent = nullptr);
    Q_INVOKABLE void play(const QString &romaji);
    Q_INVOKABLE void playEffect(const QString &name);
    bool isPlaying() const;

signals:
    void playingChanged();

private:
    QString materialize(const QString &romaji);
    QString materializeEffect(const QString &name);
    QString cacheResource(QString &dir, const QString &folder, const QString &name, const QStringList &resources);
    void playFile(const QString &path);
    void playEffectFile(const QString &path);
    void startPending();
    void startEffect();

    QMediaPlayer *m_player = nullptr;
    QAudioOutput *m_audio = nullptr;
    QMediaPlayer *m_effectPlayer = nullptr;
    QAudioOutput *m_effectAudio = nullptr;
    QString m_dir;
    QString m_effectDir;
    QUrl m_pendingUrl;
    QUrl m_effectPending;
};
