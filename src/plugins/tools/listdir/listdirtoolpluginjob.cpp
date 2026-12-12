/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "listdirtoolpluginjob.h"
#include "kaichat_listdirplugin_debug.h"
#include "listdirtoolutils.h"
#include <KLocalizedString>
using namespace Qt::Literals::StringLiterals;
ListDirToolPluginJob::ListDirToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

ListDirToolPluginJob::~ListDirToolPluginJob() = default;

void ListDirToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(KAICHAT_LISTDIR_LOG) << " Impossible to start ListDirToolPluginJob" << *this;
        deleteLater();
        return;
    }
    Q_EMIT toolInProgress(i18n("Listing directory."));
    QString directory;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == ListDirToolUtils::propertyDirectory()) {
            directory = resultTool.value;
            qCDebug(KAICHAT_LISTDIR_LOG) << "directory: " << directory;
        }
    }

    QString out;
    const QString directoryPath = ListDirToolUtils::directoryPath(directory);
    if (directoryPath.isEmpty()) {
        qCWarning(KAICHAT_LISTDIR_LOG) << "Refused directory:" << directory;
        out = i18n("Directory \"%1\" is not allowed: it must be an existing directory inside \"%2\".", directory, ListDirToolUtils::rootDirectory());
    } else {
        // TODO list the entries of directoryPath (files and subdirectories, recursive? hidden files? limit?)
        out = i18n("List directory is not implemented yet.");
    }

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

#include "moc_listdirtoolpluginjob.cpp"
