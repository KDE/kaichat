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

    // TODO implement it.
    QString out = i18n("Executing shell commands is not implemented yet.");

    const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
        .content = std::move(out),
        .messageUuid = mMessageUuid,
        .chatId = mChatId,
        .toolIdentifier = mToolIdentifier,
        .attachementInfoList = {},
    };
    Q_EMIT finished(info);
    deleteLater();
}

#include "moc_executeshellcommandtoolpluginjob.cpp"
