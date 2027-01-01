/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "searchfiletoolpluginjob.h"
#include "kaichat_searchfileplugin_debug.h"
#include "searchfiletoolutils.h"
#include <KLocalizedString>
#include <QDirIterator>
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
    QString directory;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == SearchFileToolUtils::propertyPattern()) {
            pattern = resultTool.value;
            qCDebug(KAICHAT_SEARCHFILE_LOG) << "pattern: " << pattern;
        } else if (resultTool.keyTool == SearchFileToolUtils::propertyRootDirectory()) {
            directory = resultTool.value;
            qCDebug(KAICHAT_SEARCHFILE_LOG) << "directory: " << directory;
        }
    }

    QString out;
    const QString directoryPath = SearchFileToolUtils::directoryPath(directory);
    if (pattern.trimmed().isEmpty()) {
        out = i18n("No search pattern given.");
    } else if (directoryPath.isEmpty()) {
        qCWarning(KAICHAT_SEARCHFILE_LOG) << "Refused directory:" << directory;
        out = i18n("Directory \"%1\" is not allowed: it must be an existing directory inside \"%2\".", directory, SearchFileToolUtils::rootDirectory());
    } else {
        // Max number of result
        constexpr qsizetype maxResults = 200;
        QStringList entries;
        bool truncated = false;
        QDirIterator it(directoryPath, {pattern}, QDir::Files | QDir::NoSymLinks | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            if (entries.size() == maxResults) {
                truncated = true;
                break;
            }
            entries.append(it.next());
        }
        if (entries.isEmpty()) {
            out = i18n("No file matching \"%1\" found in \"%2\".", pattern, directoryPath);
        } else {
            out = entries.join(u'\n');
            if (truncated) {
                out += u'\n' + i18n("Only the first %1 results are shown: use a more precise pattern.", maxResults);
            }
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

#include "moc_searchfiletoolpluginjob.cpp"
