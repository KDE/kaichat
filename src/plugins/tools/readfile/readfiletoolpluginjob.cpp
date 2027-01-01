/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "readfiletoolpluginjob.h"
#include "kaichat_readfileplugin_debug.h"
#include "readfiletoolutils.h"
#include <KLocalizedString>
#include <QFile>

using namespace Qt::Literals::StringLiterals;
ReadFileToolPluginJob::ReadFileToolPluginJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateTextToolPluginJob{parent}
{
}

ReadFileToolPluginJob::~ReadFileToolPluginJob() = default;

void ReadFileToolPluginJob::start()
{
    if (!canStart()) {
        qCWarning(KAICHAT_READFILE_LOG) << " Impossible to start ReadFileToolPluginJob" << *this;
        deleteLater();
        return;
    }
    Q_EMIT toolInProgress(i18n("Reading file."));
    QString fileName;
    int offset = 1;
    int limit = ReadFileToolUtils::defaultLimit;
    for (const auto &resultTool : std::as_const(mToolArguments)) {
        if (resultTool.keyTool == ReadFileToolUtils::propertyFileName()) {
            fileName = resultTool.value;
            qCDebug(KAICHAT_READFILE_LOG) << "fileName: " << fileName;
        } else if (resultTool.keyTool == ReadFileToolUtils::propertyOffset()) {
            bool ok = false;
            if (const int value = resultTool.value.toInt(&ok); ok) {
                offset = value;
            }
        } else if (resultTool.keyTool == ReadFileToolUtils::propertyLimit()) {
            bool ok = false;
            if (const int value = resultTool.value.toInt(&ok); ok) {
                limit = value;
            }
        }
    }

    QString out;
    const QString filePath = ReadFileToolUtils::filePath(fileName);
    if (filePath.isEmpty()) {
        qCWarning(KAICHAT_READFILE_LOG) << "Refused file name:" << fileName;
        out = i18n("File \"%1\" is not allowed: it must be an existing file inside \"%2\".", fileName, ReadFileToolUtils::rootDirectory());
    } else {
        QFile file(filePath);
        if (file.size() > ReadFileToolUtils::maximumFileSize) {
            out = i18n("File \"%1\" is too big to be read.", fileName);
        } else if (!file.open(QIODevice::ReadOnly)) {
            out = i18n("File \"%1\" cannot be read: %2.", fileName, file.errorString());
        } else {
            const QByteArray data = file.read(ReadFileToolUtils::maximumFileSize);
            if (ReadFileToolUtils::isBinary(data)) {
                out = i18n("File \"%1\" is a binary file.", fileName);
            } else {
                const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(QString::fromUtf8(data), offset, limit);
                if (range.totalLines == 0) {
                    out = i18n("File \"%1\" is empty.", fileName);
                } else if (range.firstLine == 0) {
                    out = i18n("Offset %1 is past the end of \"%2\", which has %3 lines.", offset, fileName, range.totalLines);
                } else {
                    out = range.text;
                    if (range.firstLine > 1 || range.lastLine < range.totalLines) {
                        out += u"\n\n"_s
                            + i18n("[Lines %1 to %2 of %3 shown. Use offset and limit to read other lines.]",
                                   range.firstLine,
                                   range.lastLine,
                                   range.totalLines);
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

#include "moc_readfiletoolpluginjob.cpp"
