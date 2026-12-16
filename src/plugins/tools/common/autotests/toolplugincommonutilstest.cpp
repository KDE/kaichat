/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "toolplugincommonutilstest.h"
#include "toolplugincommonutils.h"
#include <KConfigGroup>
#include <KSharedConfig>
#include <QStandardPaths>
#include <QTest>
QTEST_GUILESS_MAIN(ToolPluginCommonUtilsTest)
using namespace Qt::Literals::StringLiterals;
namespace
{
constexpr auto groupName = "ToolPluginCommonUtilsTest"_L1;
constexpr auto key = "Directory"_L1;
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

#include "moc_toolplugincommonutilstest.cpp"
