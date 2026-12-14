/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "executeshellcommandtoolpluginjob.h"
#include "executeshellcommandtoolutils.h"
#include "kaichat_executeshellcommandplugin_debug.h"
#include <KLocalizedString>
#include <QProcess>

using namespace Qt::Literals::StringLiterals;
ExecuteShellCommandToolPluginJob::ExecuteShellCommandToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

ExecuteShellCommandToolPluginJob::~ExecuteShellCommandToolPluginJob() = default;

void ExecuteShellCommandToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(KAICHAT_EXECUTESHELLCOMMAND_LOG) << " Impossible to start ExecuteShellCommandToolPluginJob" << *this;
        deleteLater();
        return;
    }
    Q_EMIT toolInProgress(i18n("Executing shell command."));
    QString command;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == ExecuteShellCommandToolUtils::propertyCommand()) {
            command = resultTool.value;
            qCDebug(KAICHAT_EXECUTESHELLCOMMAND_LOG) << "command: " << command;
        }
    }
#if 0 // TODO
    auto proc = new QProcess(this);
    QStringList args{u"--line-number"_s, u"--max-count=20"_s, u"--max-columns=300"_s, u"--no-heading"_s};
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
            qCWarning(KAICHAT_EXECUTESHELLCOMMAND_LOG) << "rg failed with exit code" << exitCode << out;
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
#endif
}

#include "moc_executeshellcommandtoolpluginjob.cpp"
