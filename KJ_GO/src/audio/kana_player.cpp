#include "kana_player.h"

#include <QAudioOutput>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMediaPlayer>
#include <QStandardPaths>
#include <QStringList>
#include <QTimer>
#include <QUrl>
#include <QDebug>

KanaPlayer::KanaPlayer(QObject *parent)
    : QObject(parent)
{
    m_audio = new QAudioOutput(this);
    m_audio->setVolume(1.0);
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(m_audio);
    m_effectAudio = new QAudioOutput(this);
    m_effectAudio->setVolume(1.0);
    m_effectPlayer = new QMediaPlayer(this);
    m_effectPlayer->setAudioOutput(m_effectAudio);
    QObject::connect(m_player, &QMediaPlayer::errorOccurred, m_player, [](QMediaPlayer::Error, const QString &message) {
        qWarning() << "kana audio:" << message;
    });
    QObject::connect(m_effectPlayer, &QMediaPlayer::errorOccurred, m_effectPlayer, [](QMediaPlayer::Error, const QString &message) {
        qWarning() << "game audio:" << message;
    });
    QObject::connect(m_player, &QMediaPlayer::playbackStateChanged, this, [this](QMediaPlayer::PlaybackState) {
        emit playingChanged();
    });
    QObject::connect(m_player, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            if (m_pendingUrl.isEmpty())
                m_player->stop();
            return;
        }
        if (status == QMediaPlayer::LoadedMedia || status == QMediaPlayer::BufferedMedia)
            QTimer::singleShot(0, this, [this] { startPending(); });
    });
    QObject::connect(m_effectPlayer, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            if (m_effectPending.isEmpty())
                m_effectPlayer->stop();
            return;
        }
        if (status == QMediaPlayer::LoadedMedia || status == QMediaPlayer::BufferedMedia)
            QTimer::singleShot(0, this, [this] { startEffect(); });
    });
}

void KanaPlayer::startPending()
{
    if (m_pendingUrl.isEmpty() || m_player->source() != m_pendingUrl)
        return;
    const auto status = m_player->mediaStatus();
    if (status != QMediaPlayer::LoadedMedia && status != QMediaPlayer::BufferedMedia)
        return;
    m_pendingUrl.clear();
    m_player->setPosition(0);
    m_player->play();
}

void KanaPlayer::startEffect()
{
    if (m_effectPending.isEmpty() || m_effectPlayer->source() != m_effectPending)
        return;
    const auto status = m_effectPlayer->mediaStatus();
    if (status != QMediaPlayer::LoadedMedia && status != QMediaPlayer::BufferedMedia)
        return;
    m_effectPending.clear();
    m_effectPlayer->setPosition(0);
    m_effectPlayer->play();
}

bool KanaPlayer::isPlaying() const
{
    return m_player && m_player->playbackState() == QMediaPlayer::PlayingState;
}

QString KanaPlayer::cacheResource(QString &dir, const QString &folder, const QString &name, const QStringList &resources)
{
    if (name.isEmpty() || name.contains(QLatin1Char('/')) || name.contains(QLatin1Char('\\'))
        || name.contains(QLatin1String("..")))
        return {};

    if (dir.isEmpty()) {
        dir = QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + QLatin1Char('/') + folder;
        QDir().mkpath(dir);
    }

    const QString dest = dir + QLatin1Char('/') + name + QStringLiteral(".mp3");
    if (QFileInfo::exists(dest) && QFileInfo(dest).size() > 500)
        return dest;

    QByteArray bytes;
    for (const QString &resource : resources) {
        QFile in(resource);
        if (!in.open(QIODevice::ReadOnly))
            continue;
        bytes = in.readAll();
        if (bytes.size() > 500)
            break;
        bytes.clear();
    }
    if (bytes.size() <= 500)
        return {};
    QFile out(dest);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return {};
    if (out.write(bytes) != bytes.size())
        return {};
    out.close();
    return dest;
}

QString KanaPlayer::materialize(const QString &romaji)
{
    const QStringList folders = {
        QStringLiteral("seion"),
        QStringLiteral("dakuon"),
        QStringLiteral("handakuon"),
        QStringLiteral("yoon"),
    };
    QStringList resources;
    resources.reserve(folders.size());
    for (const QString &folder : folders)
        resources.append(QStringLiteral(":/qt/qml/KJ_GO/audio/%1/%2.mp3").arg(folder, romaji));
    return cacheResource(m_dir, QStringLiteral("kana"), romaji, resources);
}

QString KanaPlayer::materializeEffect(const QString &name)
{
    return cacheResource(m_effectDir, QStringLiteral("game"), name, {
        QStringLiteral(":/qt/qml/KJ_GO/audio/game/%1.mp3").arg(name)
    });
}

void KanaPlayer::play(const QString &romaji)
{
    playFile(materialize(romaji));
}

void KanaPlayer::playEffect(const QString &name)
{
    playEffectFile(materializeEffect(name));
}

void KanaPlayer::playFile(const QString &path)
{
    if (path.isEmpty())
        return;

    const QUrl url = QUrl::fromLocalFile(path);
    const auto status = m_player->mediaStatus();
    const bool sameAndReady = m_player->source() == url
        && (status == QMediaPlayer::LoadedMedia
            || status == QMediaPlayer::BufferedMedia
            || status == QMediaPlayer::EndOfMedia);

    m_player->stop();
    if (sameAndReady) {
        m_pendingUrl.clear();
        m_player->setPosition(0);
        m_player->play();
        return;
    }

    m_pendingUrl = url;
    m_player->setSource(url);
    QTimer::singleShot(0, this, [this] { startPending(); });
}

void KanaPlayer::playEffectFile(const QString &path)
{
    if (path.isEmpty())
        return;

    const QUrl url = QUrl::fromLocalFile(path);
    const auto status = m_effectPlayer->mediaStatus();
    const bool sameAndReady = m_effectPlayer->source() == url
        && (status == QMediaPlayer::LoadedMedia
            || status == QMediaPlayer::BufferedMedia
            || status == QMediaPlayer::EndOfMedia);

    m_effectPlayer->stop();
    if (sameAndReady) {
        m_effectPending.clear();
        m_effectPlayer->setPosition(0);
        m_effectPlayer->play();
        return;
    }

    m_effectPending = url;
    m_effectPlayer->setSource(url);
    QTimer::singleShot(0, this, [this] { startEffect(); });
}
