/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kaichatpurposejob.h"
#include <KIO/CommandLauncherJob>
#include <QJsonArray>
#include <QUrl>

using namespace Qt::StringLiterals;

KAIChatPurposeJob::KAIChatPurposeJob(QObject *parent)
    : Purpose::Job(parent)
{
}

KAIChatPurposeJob::~KAIChatPurposeJob() = default;

void KAIChatPurposeJob::start()
{
    QStringList args{u"--quick-ask"_s};
    QStringList messageParts;
    if (const QString title = data().value("title"_L1).toString(); !title.isEmpty()) {
        messageParts.append(title);
    }
    const QJsonArray urls = data().value("urls"_L1).toArray();
    for (const auto &val : urls) {
        const QUrl url(val.toString());
        if (url.isLocalFile()) {
            args << u"--attach"_s << url.toLocalFile();
        } else if (!url.isEmpty()) {
            messageParts.append(url.toString());
        }
    }
    if (!messageParts.isEmpty()) {
        args << u"--ask-message"_s << messageParts.join(u' ');
    }

    auto *job = new KIO::CommandLauncherJob(u"kaichat"_s, args, this);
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
