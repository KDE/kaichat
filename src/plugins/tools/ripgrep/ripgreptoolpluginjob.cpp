/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "ripgreptoolpluginjob.h"
#include "kaichat_ripgrepplugin_debug.h"
#include "ripgreptoolutils.h"
#include <KLocalizedString>
#include <QProcess>
#include <TextAddonsWidgets/ExecutableUtils>
using namespace Qt::Literals::StringLiterals;
RipgrepToolPluginJob::RipgrepToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

RipgrepToolPluginJob::~RipgrepToolPluginJob() = default;

void RipgrepToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(KAICHAT_RIPGREP_LOG) << " Impossible to start RipgrepToolPluginJob" << *this;
        deleteLater();
        return;
    }
    Q_EMIT toolInProgress(i18n("Searching text."));
    const QString rg = TextAddonsWidgets::ExecutableUtils::findExecutable(u"rg"_s);
    if (rg.isEmpty()) {
        const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
            .content = i18n("rg executable not found."),
            .messageUuid = mMessageUuid,
            .chatId = mChatId,
            .toolIdentifier = mToolIdentifier,
            .attachementInfoList = {},
        };
        Q_EMIT finished(info);
        deleteLater();
        return;
    }
    QString pattern;
    QString rootDirectory;
    bool caseSensitive = true;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == RipgrepToolUtils::propertyPattern()) {
            pattern = resultTool.value;
            qCDebug(KAICHAT_RIPGREP_LOG) << "pattern: " << pattern;
        } else if (resultTool.keyTool == RipgrepToolUtils::propertyRootDirectory()) {
            rootDirectory = resultTool.value;
            qCDebug(KAICHAT_RIPGREP_LOG) << "rootDirectory: " << rootDirectory;
        } else if (resultTool.keyTool == RipgrepToolUtils::propertyCaseSensitive()) {
            caseSensitive = resultTool.value.compare(u"false"_s, Qt::CaseInsensitive) != 0;
            qCDebug(KAICHAT_RIPGREP_LOG) << "caseSensitive: " << caseSensitive;
        }
    }

    const QString searchDirectory = RipgrepToolUtils::searchDirectory(rootDirectory);
    if (searchDirectory.isEmpty()) {
        qCWarning(KAICHAT_RIPGREP_LOG) << "Refused search directory:" << rootDirectory;
        const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
            .content =
                i18n("Directory \"%1\" is not allowed: it must be an existing directory inside \"%2\".", rootDirectory, RipgrepToolUtils::rootDirectory()),
            .messageUuid = mMessageUuid,
            .chatId = mChatId,
            .toolIdentifier = mToolIdentifier,
            .attachementInfoList = {},
        };
        Q_EMIT finished(info);
        deleteLater();
        return;
    }

    auto proc = new QProcess(this);
    QStringList args{u"--line-number"_s, u"--max-count=20"_s, u"--max-columns=300"_s, u"--no-heading"_s};
    if (!caseSensitive) {
        args << u"--ignore-case"_s;
    }
    args << u"--"_s << pattern << searchDirectory;
    proc->setStandardInputFile(QProcess::nullDevice());
    connect(proc, &QProcess::finished, this, [this, proc](int exitCode) {
        QString out;
        switch (exitCode) {
        case 0: {
            // Avoid to send a huge result to the model
            constexpr qsizetype maxOutputSize = 16000;
            out = QString::fromUtf8(proc->readAllStandardOutput());
            if (out.size() > maxOutputSize) {
                out.truncate(maxOutputSize);
                out += u'\n' + i18n("(Result truncated)");
            }
            break;
        }
        case 1:
            out = i18n("No match found.");
            break;
        default:
            out = i18n("Search failed: %1", QString::fromUtf8(proc->readAllStandardError()));
            qCWarning(KAICHAT_RIPGREP_LOG) << "rg failed with exit code" << exitCode << out;
            break;
        }
        Q_EMIT finished(
            {.content = std::move(out), .messageUuid = mMessageUuid, .chatId = mChatId, .toolIdentifier = mToolIdentifier, .attachementInfoList = {}});
        deleteLater();
    });
    connect(proc, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error) {
        if (error != QProcess::FailedToStart) {
            return;
        }
        const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
            .content = i18n("Impossible to start."),
            .messageUuid = mMessageUuid,
            .chatId = mChatId,
            .toolIdentifier = mToolIdentifier,
            .attachementInfoList = {},
        };
        Q_EMIT finished(info);
        deleteLater();
    });

    proc->start(rg, args);
}

#include "moc_ripgreptoolpluginjob.cpp"
