/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once

#include <QObject>

class ReadFileToolUtilsTest : public QObject
{
    Q_OBJECT
public:
    explicit ReadFileToolUtilsTest(QObject *parent = nullptr);
    ~ReadFileToolUtilsTest() override = default;

private Q_SLOTS:
    void shouldReturnNoLineForEmptyContent();
    void shouldReturnAllLinesByDefault();
    void shouldNotCountFinalNewlineAsALine();
    void shouldReturnRequestedRange();
    void shouldClampLimitToEndOfFile();
    void shouldUseDefaultsForInvalidOffsetAndLimit();
    void shouldReturnNoLineWhenOffsetIsPastEnd();
    void shouldStopBeforeExceedingMaximumOutputSize();
    void shouldCutSingleLineLongerThanMaximumOutputSize();
    void shouldDetectBinaryData();
};
