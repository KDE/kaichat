/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "editfiletoolpluginjob.h"
#include "editfiletoolutils.h"
#include "kaichat_editfileplugin_debug.h"
#include "toolplugincommonutils.h"
#include <KLocalizedString>
#include <QFile>
#include <QSaveFile>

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
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly)) {
            out = i18n("File \"%1\" cannot be read: %2.", fileName, file.errorString());
        } else {
            QByteArray data = file.readAll();
            file.close();
            const QByteArray oldData = oldText.toUtf8();
            const qsizetype index = data.indexOf(oldData);
            if (index == -1) {
                out = i18n("The text to replace was not found in \"%1\".", fileName);
            } else if (data.indexOf(oldData, index + 1) != -1) {
                out = i18n("The text to replace is not unique in \"%1\": add more context.", fileName);
            } else {
                data.replace(index, oldData.size(), newText.toUtf8());
                QSaveFile resultFile(filePath);
                if (!resultFile.open(QIODevice::WriteOnly)) {
                    out = i18n("File \"%1\" is not writable: %2.", fileName, resultFile.errorString());
                } else if (resultFile.write(data) != data.size()) {
                    out = i18n("Could not write all data to file.");
                } else if (!resultFile.commit()) {
                    out = i18n("Could not finalize the file.");
                } else {
                    out = i18n("Content saved in \"%1\".", fileName);
                }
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

#include "moc_editfiletoolpluginjob.cpp"
