/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "readfiletoolutils.h"
#include "toolplugincommonutils.h"
#include <QDir>
#include <QList>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "ReadFileToolPlugin"_L1;
constexpr auto myRootDirectoryKey = "RootDirectory"_L1;
constexpr qsizetype binaryCheckSize = 8192;
}

QString ReadFileToolUtils::rootDirectory()
{
    return ToolPluginCommonUtils::readDirectory(myConfigGroupName, myRootDirectoryKey, QDir::homePath());
}

void ReadFileToolUtils::setRootDirectory(const QString &directory)
{
    ToolPluginCommonUtils::writeDirectory(myConfigGroupName, myRootDirectoryKey, directory);
}

QString ReadFileToolUtils::propertyFileName()
{
    return u"fileName"_s;
}

QString ReadFileToolUtils::propertyOffset()
{
    return u"offset"_s;
}

QString ReadFileToolUtils::propertyLimit()
{
    return u"limit"_s;
}

QString ReadFileToolUtils::filePath(const QString &requestedFileName)
{
    return ToolPluginCommonUtils::existingFilePath(rootDirectory(), requestedFileName);
}

bool ReadFileToolUtils::isBinary(QByteArrayView data)
{
    return data.first(std::min(data.size(), binaryCheckSize)).contains('\0');
}

ReadFileToolUtils::LineRange ReadFileToolUtils::extractLines(const QString &content, int offset, int limit)
{
    LineRange range;
    if (content.isEmpty()) {
        return range;
    }
    QList<QStringView> lines = QStringView(content).split(u'\n');
    // A final newline ends the last line, it doesn't start a new one
    if (content.endsWith(u'\n')) {
        lines.removeLast();
    }
    range.totalLines = static_cast<int>(lines.size());
    if (offset < 1) {
        offset = 1;
    }
    if (limit < 1) {
        limit = defaultLimit;
    }
    if (offset > range.totalLines) {
        return range;
    }

    const int end = static_cast<int>(std::min<qint64>(qint64(offset) + limit - 1, range.totalLines));
    int line = offset;
    for (; line <= end; ++line) {
        const QStringView lineText = lines.at(line - 1);
        const qsizetype separatorSize = range.text.isEmpty() ? 0 : 1;
        if (range.text.size() + separatorSize + lineText.size() > maximumOutputSize) {
            if (line == offset) {
                // A single line that is too long is cut rather than dropped
                range.text = lineText.first(maximumOutputSize).toString();
                ++line;
            }
            break;
        }
        if (separatorSize) {
            range.text += u'\n';
        }
        range.text += lineText;
    }
    range.firstLine = offset;
    range.lastLine = line - 1;
    return range;
}
