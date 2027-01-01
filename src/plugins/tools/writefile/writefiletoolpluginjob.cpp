/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "writefiletoolpluginjob.h"
#include "kaichat_writefileplugin_debug.h"
#include "toolplugincommonutils.h"
#include "writefiletoolutils.h"
#include <KLocalizedString>
#include <QFileInfo>
#include <QSaveFile>

using namespace Qt::Literals::StringLiterals;
WriteFileToolPluginJob::WriteFileToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

WriteFileToolPluginJob::~WriteFileToolPluginJob() = default;

void WriteFileToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(KAICHAT_WRITEFILE_LOG) << " Impossible to start WriteFileToolPluginJob" << *this;
        deleteLater();
        return;
    }
    Q_EMIT toolInProgress(i18n("Writing file."));
    QString fileName;
    QString content;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == WriteFileToolUtils::propertyFileName()) {
            fileName = resultTool.value;
            qCDebug(KAICHAT_WRITEFILE_LOG) << "fileName: " << fileName;
        } else if (resultTool.keyTool == WriteFileToolUtils::propertyContent()) {
            content = resultTool.value;
        }
    }

    QString out;
    const QString filePath = ToolPluginCommonUtils::outputFilePath(fileName, WriteFileToolUtils::outputDirectory());
    if (filePath.isEmpty()) {
        qCWarning(KAICHAT_WRITEFILE_LOG) << "Refused file name:" << fileName;
        out = i18n("File \"%1\" is not allowed: it must be inside \"%2\".", fileName, WriteFileToolUtils::outputDirectory());
    } else {
        if (QFileInfo(filePath).exists()) {
            out = i18n("File \"%1\" already exists.", fileName);
        } else {
            QSaveFile file(filePath);
            if (!file.open(QIODevice::WriteOnly)) {
                out = i18n("File \"%1\" is not writable: %2.", fileName, file.errorString());
            } else {
                const QByteArray data = content.toUtf8();
                if (file.write(data) != data.size()) {
                    out = i18n("Could not write all data to file.");
                } else {
                    if (!file.commit()) {
                        out = i18n("Could not finalize the file.");
                    } else {
                        out = i18n("Content saved in \"%1\".", fileName);
                    }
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

#include "moc_writefiletoolpluginjob.cpp"
