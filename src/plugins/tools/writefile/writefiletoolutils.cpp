/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "writefiletoolutils.h"
#include "toolplugincommonutils.h"
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "WriteFileToolPlugin"_L1;
constexpr auto myOutputDirectoryKey = "OutputDirectory"_L1;
}

QString WriteFileToolUtils::outputDirectory()
{
    return ToolPluginCommonUtils::readDirectory(myConfigGroupName, myOutputDirectoryKey, QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
}

void WriteFileToolUtils::setOutputDirectory(const QString &directory)
{
    ToolPluginCommonUtils::writeDirectory(myConfigGroupName, myOutputDirectoryKey, directory);
}

QString WriteFileToolUtils::propertyFileName()
{
    return u"fileName"_s;
}

QString WriteFileToolUtils::propertyContent()
{
    return u"content"_s;
}

QString WriteFileToolUtils::outputFilePath(const QString &requestedFileName)
{
    if (requestedFileName.isEmpty()) {
        return {};
    }
    const QString root = QFileInfo(outputDirectory()).canonicalFilePath();
    if (root.isEmpty()) {
        return {};
    }
    const QFileInfo info(QDir(root), requestedFileName);
    if (info.fileName().isEmpty() || info.isDir() || info.isSymLink()) {
        return {};
    }
    const QString parentDirectory = info.dir().canonicalPath();
    if (!ToolPluginCommonUtils::isInsideDirectory(root, parentDirectory)) {
        return {};
    }
    return QDir(parentDirectory).filePath(info.fileName());
}
