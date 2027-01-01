/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "listdirtoolpluginjob.h"
#include "kaichat_listdirplugin_debug.h"
#include "listdirtoolutils.h"
#include <KLocalizedString>
#include <QDir>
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
        QDir dir(directoryPath);
        dir.setFilter(QDir::Files | QDir::Dirs | QDir::NoSymLinks | QDir::NoDotAndDotDot);

        const QFileInfoList list = dir.entryInfoList();
        if (list.isEmpty()) {
            out = i18n("Directory \"%1\" is empty.", directory);
        } else {
            QStringList entries;
            entries.reserve(list.size());
            for (const QFileInfo &fileInfo : list) {
                entries.append(u"%1 (%2)"_s.arg(fileInfo.absoluteFilePath(), fileInfo.isDir() ? u"directory"_s : u"file"_s));
            }
            out = entries.join(u'\n');
        }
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
