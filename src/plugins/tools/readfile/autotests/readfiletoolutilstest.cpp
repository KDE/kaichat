/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "readfiletoolutilstest.h"
#include "../readfiletoolutils.h"
#include <QTest>
QTEST_GUILESS_MAIN(ReadFileToolUtilsTest)
using namespace Qt::Literals::StringLiterals;

ReadFileToolUtilsTest::ReadFileToolUtilsTest(QObject *parent)
    : QObject{parent}
{
}

void ReadFileToolUtilsTest::shouldReturnNoLineForEmptyContent()
{
    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(QString(), 1, 10);

    // THEN
    QCOMPARE(range.totalLines, 0);
    QCOMPARE(range.firstLine, 0);
    QCOMPARE(range.lastLine, 0);
    QVERIFY(range.text.isEmpty());
}

void ReadFileToolUtilsTest::shouldReturnAllLinesByDefault()
{
    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(u"a\nb\nc"_s, 1, ReadFileToolUtils::defaultLimit);

    // THEN
    QCOMPARE(range.text, u"a\nb\nc"_s);
    QCOMPARE(range.firstLine, 1);
    QCOMPARE(range.lastLine, 3);
    QCOMPARE(range.totalLines, 3);
}

void ReadFileToolUtilsTest::shouldNotCountFinalNewlineAsALine()
{
    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(u"a\nb\n"_s, 1, 10);

    // THEN
    QCOMPARE(range.text, u"a\nb"_s);
    QCOMPARE(range.totalLines, 2);
    QCOMPARE(range.lastLine, 2);
}

void ReadFileToolUtilsTest::shouldReturnRequestedRange()
{
    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(u"1\n2\n3\n4\n5\n"_s, 2, 3);

    // THEN
    QCOMPARE(range.text, u"2\n3\n4"_s);
    QCOMPARE(range.firstLine, 2);
    QCOMPARE(range.lastLine, 4);
    QCOMPARE(range.totalLines, 5);
}

void ReadFileToolUtilsTest::shouldClampLimitToEndOfFile()
{
    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(u"1\n2\n3"_s, 2, std::numeric_limits<int>::max());

    // THEN
    QCOMPARE(range.text, u"2\n3"_s);
    QCOMPARE(range.lastLine, 3);
}

void ReadFileToolUtilsTest::shouldUseDefaultsForInvalidOffsetAndLimit()
{
    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(u"1\n2\n3"_s, -4, 0);

    // THEN
    QCOMPARE(range.text, u"1\n2\n3"_s);
    QCOMPARE(range.firstLine, 1);
    QCOMPARE(range.lastLine, 3);
}

void ReadFileToolUtilsTest::shouldReturnNoLineWhenOffsetIsPastEnd()
{
    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(u"1\n2"_s, 3, 10);

    // THEN
    QCOMPARE(range.totalLines, 2);
    QCOMPARE(range.firstLine, 0);
    QCOMPARE(range.lastLine, 0);
    QVERIFY(range.text.isEmpty());
}

void ReadFileToolUtilsTest::shouldStopBeforeExceedingMaximumOutputSize()
{
    // GIVEN
    const QString line(ReadFileToolUtils::maximumOutputSize / 2, u'x');
    const QString content = line + u'\n' + line + u'\n' + line;

    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(content, 1, 10);

    // THEN
    QCOMPARE(range.text, line);
    QCOMPARE(range.firstLine, 1);
    QCOMPARE(range.lastLine, 1);
    QCOMPARE(range.totalLines, 3);
}

void ReadFileToolUtilsTest::shouldCutSingleLineLongerThanMaximumOutputSize()
{
    // GIVEN
    const QString content = QString(ReadFileToolUtils::maximumOutputSize + 10, u'x') + u"\nnext"_s;

    // WHEN
    const ReadFileToolUtils::LineRange range = ReadFileToolUtils::extractLines(content, 1, 10);

    // THEN
    QCOMPARE(range.text.size(), ReadFileToolUtils::maximumOutputSize);
    QCOMPARE(range.firstLine, 1);
    QCOMPARE(range.lastLine, 1);
    QCOMPARE(range.totalLines, 2);
}

void ReadFileToolUtilsTest::shouldDetectBinaryData()
{
    // WHEN / THEN
    QVERIFY(!ReadFileToolUtils::isBinary("plain text\n"));
    QVERIFY(!ReadFileToolUtils::isBinary(QByteArray()));
    QVERIFY(ReadFileToolUtils::isBinary(QByteArray("abc\0def", 7)));
}

#include "moc_readfiletoolutilstest.cpp"
