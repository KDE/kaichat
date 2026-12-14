/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "editfiletoolpluginjob.h"
#include "editfiletoolutils.h"
#include "kaichat_editfileplugin_debug.h"
#include "toolplugincommonutils.h"
#include <KLocalizedString>

using namespace Qt::Literals::StringLiterals;
EditFileToolPluginJob::EditFileToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

EditFileToolPluginJob::~EditFileToolPluginJob() = default;

void EditFileToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(KAICHAT_EDITFILE_LOG) << " Impossible to start EditFileToolPluginJob" << *this;
        deleteLater();
        return;
    }
    Q_EMIT toolInProgress(i18n("Editing file."));
    QString fileName;
    QString oldText;
    QString newText;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == EditFileToolUtils::propertyFileName()) {
            fileName = resultTool.value;
            qCDebug(KAICHAT_EDITFILE_LOG) << "fileName: " << fileName;
        } else if (resultTool.keyTool == EditFileToolUtils::propertyOldText()) {
            oldText = resultTool.value;
        } else if (resultTool.keyTool == EditFileToolUtils::propertyNewText()) {
            newText = resultTool.value;
        }
    }

    QString out;
    const QString filePath = ToolPluginCommonUtils::outputFilePath(fileName, EditFileToolUtils::outputDirectory());
    if (filePath.isEmpty()) {
        qCWarning(KAICHAT_EDITFILE_LOG) << "Refused file name:" << fileName;
        out = i18n("File \"%1\" is not allowed: it must be inside \"%2\".", fileName, EditFileToolUtils::outputDirectory());
    } else if (oldText.isEmpty()) {
        out = i18n("The text to replace is empty.");
    } else {
        //  - read filePath (UTF-8), fail if it does not exist or is not readable
        //  - count the occurrences of oldText: refuse 0 ("not found") and more than 1 ("not unique")
        //  - replace it with newText and write the result back with QSaveFile
        out = i18n("Editing file \"%1\" is not implemented yet.", fileName);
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

#include "moc_editfiletoolpluginjob.cpp"
