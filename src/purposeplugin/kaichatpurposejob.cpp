/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kaichatpurposejob.h"
#include <KIO/CommandLauncherJob>
#include <QFile>
#include <QJsonArray>
#include <QMimeDatabase>
#include <QUrl>

using namespace Qt::StringLiterals;

namespace
{
// A command line argument is limited to 128 KiB on Linux (MAX_ARG_STRLEN)
constexpr qint64 maximumInlineTextSize = 64 * 1024;

[[nodiscard]] QString readTextFile(const QString &fileName)
{
    if (!QMimeDatabase().mimeTypeForFile(fileName).inherits(u"text/plain"_s)) {
        return {};
    }
    QFile file(fileName);
    if (file.size() > maximumInlineTextSize || !file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return QString::fromUtf8(file.readAll());
}
}

KAIChatPurposeJob::KAIChatPurposeJob(const QString &prompt, QObject *parent)
    : Purpose::Job(parent)
    , mPrompt(prompt)
{
}

KAIChatPurposeJob::~KAIChatPurposeJob() = default;

void KAIChatPurposeJob::start()
{
    QStringList args{u"--quick-ask"_s};
    if (!mPrompt.isEmpty()) {
        args << u"--prompt"_s << mPrompt;
    }
    QStringList messageParts;
    if (const QString title = data().value("title"_L1).toString(); !title.isEmpty()) {
        messageParts.append(title);
    }
    const QJsonArray urls = data().value("urls"_L1).toArray();
    for (const auto &val : urls) {
        const QUrl url(val.toString());
        if (url.isLocalFile()) {
            const QString fileName = url.toLocalFile();
            if (const QString text = readTextFile(fileName); !text.trimmed().isEmpty()) {
                messageParts.append(text);
            } else {
                args << u"--attach"_s << fileName;
            }
        } else if (!url.isEmpty()) {
            messageParts.append(url.toString());
        }
    }
    if (!messageParts.isEmpty()) {
        args << u"--ask-message"_s << messageParts.join(u'\n');
    }

    auto job = new KIO::CommandLauncherJob(u"kaichat"_s, args, this);
    job->setDesktopName(u"org.kde.kaichat"_s);
    connect(job, &KJob::result, this, [this](KJob *job) {
        if (job->error()) {
            setError(job->error());
            setErrorText(job->errorString());
        } else {
            setOutput({{u"url"_s, QString()}});
        }
        emitResult();
    });
    job->start();
}

#include "moc_kaichatpurposejob.cpp"
