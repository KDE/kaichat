/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "editfiletoolutils.h"
#include "toolplugincommonutils.h"
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>

using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto myConfigGroupName = "EditFileToolPlugin"_L1;
constexpr auto myOutputDirectoryKey = "OutputDirectory"_L1;
}

QString EditFileToolUtils::outputDirectory()
{
    return ToolPluginCommonUtils::readDirectory(myConfigGroupName, myOutputDirectoryKey, QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation));
}

void EditFileToolUtils::setOutputDirectory(const QString &directory)
{
    ToolPluginCommonUtils::writeDirectory(myConfigGroupName, myOutputDirectoryKey, directory);
}

QString EditFileToolUtils::propertyFileName()
{
    return u"fileName"_s;
}

QString EditFileToolUtils::propertyOldText()
{
    return u"oldText"_s;
}

QString EditFileToolUtils::propertyNewText()
{
    return u"newText"_s;
}

QString EditFileToolUtils::outputFilePath(const QString &requestedFileName)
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
