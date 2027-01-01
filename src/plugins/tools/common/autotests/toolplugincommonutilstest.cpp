/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "toolplugincommonutilstest.h"
#include "toolplugincommonutils.h"
#include <KConfigGroup>
#include <KSharedConfig>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>
QTEST_GUILESS_MAIN(ToolPluginCommonUtilsTest)
using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto groupName = "ToolPluginCommonUtilsTest"_L1;
constexpr auto key = "Directory"_L1;

void createFile(const QString &path)
{
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("content");
}
}

ToolPluginCommonUtilsTest::ToolPluginCommonUtilsTest(QObject *parent)
    : QObject{parent}
{
}

void ToolPluginCommonUtilsTest::initTestCase()
{
    QStandardPaths::setTestModeEnabled(true);
}

void ToolPluginCommonUtilsTest::init()
{
    KSharedConfig::openConfig()->deleteGroup(groupName);
}

void ToolPluginCommonUtilsTest::shouldReturnDefaultDirectoryWhenNothingIsWritten()
{
    // WHEN
    const QString directory = ToolPluginCommonUtils::readDirectory(groupName, key, u"/default"_s);

    // THEN
    QCOMPARE(directory, u"/default"_s);
}

void ToolPluginCommonUtilsTest::shouldReturnWrittenDirectory()
{
    // GIVEN
    ToolPluginCommonUtils::writeDirectory(groupName, key, u"/chosen"_s);

    // WHEN
    const QString directory = ToolPluginCommonUtils::readDirectory(groupName, key, u"/default"_s);

    // THEN
    QCOMPARE(directory, u"/chosen"_s);
}

void ToolPluginCommonUtilsTest::shouldReturnDefaultDirectoryAfterWritingEmptyDirectory()
{
    // GIVEN
    ToolPluginCommonUtils::writeDirectory(groupName, key, u"/chosen"_s);

    // WHEN
    ToolPluginCommonUtils::writeDirectory(groupName, key, QString());

    // THEN
    QCOMPARE(ToolPluginCommonUtils::readDirectory(groupName, key, u"/default"_s), u"/default"_s);
    QVERIFY(!KConfigGroup(KSharedConfig::openConfig(), groupName).hasKey(key));
}

void ToolPluginCommonUtilsTest::shouldReturnExistingFilePathInsideRoot()
{
    // GIVEN
    QTemporaryDir root;
    QVERIFY(root.isValid());
    QVERIFY(QDir(root.path()).mkdir(u"sub"_s));
    createFile(root.filePath(u"sub/file.txt"_s));

    // WHEN
    const QString path = ToolPluginCommonUtils::existingFilePath(root.path(), u"sub/../sub/file.txt"_s);

    // THEN
    QCOMPARE(path, QFileInfo(root.filePath(u"sub/file.txt"_s)).canonicalFilePath());
}

void ToolPluginCommonUtilsTest::shouldRefuseExistingFilePathOutsideRoot()
{
    // GIVEN
    QTemporaryDir parent;
    QVERIFY(parent.isValid());
    QVERIFY(QDir(parent.path()).mkdir(u"root"_s));
    createFile(parent.filePath(u"outside.txt"_s));

    // WHEN
    const QString relativePath = ToolPluginCommonUtils::existingFilePath(parent.filePath(u"root"_s), u"../outside.txt"_s);
    const QString absolutePath = ToolPluginCommonUtils::existingFilePath(parent.filePath(u"root"_s), parent.filePath(u"outside.txt"_s));

    // THEN
    QVERIFY(relativePath.isEmpty());
    QVERIFY(absolutePath.isEmpty());
}

void ToolPluginCommonUtilsTest::shouldRefuseExistingFilePathForDirectoryOrMissingFile()
{
    // GIVEN
    QTemporaryDir root;
    QVERIFY(root.isValid());
    QVERIFY(QDir(root.path()).mkdir(u"sub"_s));

    // WHEN / THEN
    QVERIFY(ToolPluginCommonUtils::existingFilePath(root.path(), u"sub"_s).isEmpty());
    QVERIFY(ToolPluginCommonUtils::existingFilePath(root.path(), u"missing.txt"_s).isEmpty());
    QVERIFY(ToolPluginCommonUtils::existingFilePath(root.path(), QString()).isEmpty());
}

void ToolPluginCommonUtilsTest::shouldRefuseExistingFilePathThroughSymlinkOutsideRoot()
{
#ifdef Q_OS_WIN
    QSKIP("QFile::link() creates a .lnk shortcut on Windows, not a symlink");
#endif
    // GIVEN
    QTemporaryDir parent;
    QVERIFY(parent.isValid());
    QVERIFY(QDir(parent.path()).mkdir(u"root"_s));
    createFile(parent.filePath(u"outside.txt"_s));
    QVERIFY(QFile::link(parent.filePath(u"outside.txt"_s), parent.filePath(u"root/link.txt"_s)));

    // WHEN
    const QString path = ToolPluginCommonUtils::existingFilePath(parent.filePath(u"root"_s), u"link.txt"_s);

    // THEN
    QVERIFY(path.isEmpty());
}

#include "moc_toolplugincommonutilstest.cpp"
