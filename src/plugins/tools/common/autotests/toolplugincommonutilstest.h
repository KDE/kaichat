/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QObject>

class ToolPluginCommonUtilsTest : public QObject
{
    Q_OBJECT
public:
    explicit ToolPluginCommonUtilsTest(QObject *parent = nullptr);
    ~ToolPluginCommonUtilsTest() override = default;

private Q_SLOTS:
    void initTestCase();
    void init();
    void shouldReturnDefaultDirectoryWhenNothingIsWritten();
    void shouldReturnWrittenDirectory();
    void shouldReturnDefaultDirectoryAfterWritingEmptyDirectory();
    void shouldReturnExistingFilePathInsideRoot();
    void shouldRefuseExistingFilePathOutsideRoot();
    void shouldRefuseExistingFilePathForDirectoryOrMissingFile();
    void shouldRefuseExistingFilePathThroughSymlinkOutsideRoot();
};
