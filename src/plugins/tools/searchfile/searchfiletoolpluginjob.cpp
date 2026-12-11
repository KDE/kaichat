/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "searchfiletoolpluginjob.h"
#include "kaichat_searchfileplugin_debug.h"
#include "searchfiletoolutils.h"
#include <KLocalizedString>
using namespace Qt::Literals::StringLiterals;
SearchFileToolPluginJob::SearchFileToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

SearchFileToolPluginJob::~SearchFileToolPluginJob() = default;

void SearchFileToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(KAICHAT_SEARCHFILE_LOG) << " Impossible to start SearchFileToolPluginJob" << *this;
        deleteLater();
        return;
    }
    Q_EMIT toolInProgress(i18n("Searching files."));
    QString pattern;
    QString rootDirectory;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == SearchFileToolUtils::propertyPattern()) {
            pattern = resultTool.value;
            qCDebug(KAICHAT_SEARCHFILE_LOG) << "pattern: " << pattern;
        } else if (resultTool.keyTool == SearchFileToolUtils::propertyRootDirectory()) {
            rootDirectory = resultTool.value;
            qCDebug(KAICHAT_SEARCHFILE_LOG) << "rootDirectory: " << rootDirectory;
        }
    }

    // TODO implement file search (pattern in rootDirectory)
    const TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolPluginInfo info{
        .content = i18n("Search file is not implemented yet."),
        .messageUuid = mMessageUuid,
        .chatId = mChatId,
        .toolIdentifier = mToolIdentifier,
        .attachementInfoList = {},
    };
    Q_EMIT finished(info);
    deleteLater();
}

#include "moc_searchfiletoolpluginjob.cpp"
