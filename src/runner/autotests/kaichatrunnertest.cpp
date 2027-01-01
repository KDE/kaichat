/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include <KLocalizedString>
#include <KRunner/AbstractRunnerTest>
#include <QPointer>
#include <QTest>
#include <QThread>
#include <QVariantMap>

using namespace Qt::Literals::StringLiterals;

class KAIChatRunnerTest : public KRunner::AbstractRunnerTest
{
    Q_OBJECT
private Q_SLOTS:
    void initTestCase();
    void cleanupTestCase();
    void shouldMatch_data();
    void shouldMatch();
    void shouldMatchPrompt_data();
    void shouldMatchPrompt();
    void shouldNotMatch_data();
    void shouldNotMatch();
};

void KAIChatRunnerTest::initTestCase()
{
    // Initialize KI18n in the main thread, as krunner/plasmashell do, before match() runs in the runner thread.
    KLocalizedString::setApplicationDomain("kaichat");
    initProperties();
}

void KAIChatRunnerTest::cleanupTestCase()
{
    // RunnerManager deletes the runner and its thread with deleteLater(): destroy it while the event loop can still run.
    const QPointer<KRunner::AbstractRunner> runnerPtr(runner);
    const QPointer<QThread> threadPtr(runner->thread());
    // RunnerManager connects these after quitting the thread, so they can miss QThread::finished
    connect(threadPtr, &QThread::finished, threadPtr, &QObject::deleteLater);
    connect(threadPtr, &QThread::finished, runnerPtr, &QObject::deleteLater);
    runner = nullptr;
    manager.reset();
    QTRY_VERIFY(runnerPtr.isNull());
    QTRY_VERIFY(threadPtr.isNull());
}

void KAIChatRunnerTest::shouldMatch_data()
{
    QTest::addColumn<QString>("query");
    QTest::addColumn<QString>("question");
    QTest::newRow("ai") << u"ai hello"_s << u"hello"_s;
    QTest::newRow("ask") << u"ask what is KDE?"_s << u"what is KDE?"_s;
    QTest::newRow("uppercase") << u"AI hello"_s << u"hello"_s;
    QTest::newRow("several-spaces") << u"ai    hello world  "_s << u"hello world"_s;
    QTest::newRow("summarize-alone") << u"ai summarize"_s << u"summarize"_s;
    QTest::newRow("summarize-word") << u"ai summarizer foo"_s << u"summarizer foo"_s;
}

void KAIChatRunnerTest::shouldMatch()
{
    QFETCH(QString, query);
    QFETCH(QString, question);
    const QList<KRunner::QueryMatch> matches = launchQuery(query);
    QCOMPARE(matches.count(), 2);
    for (const auto &m : matches) {
        QCOMPARE(m.data().toMap().value(u"question"_s).toString(), question);
    }
}

void KAIChatRunnerTest::shouldMatchPrompt_data()
{
    QTest::addColumn<QString>("query");
    QTest::addColumn<QString>("text");
    QTest::newRow("summarize") << u"ai summarize some long text"_s << u"some long text"_s;
    QTest::newRow("summarize-uppercase") << u"ask Summarize  some text "_s << u"some text"_s;
    QTest::newRow("explain") << u"ai explain int i = 0;"_s << u"int i = 0;"_s;
}

void KAIChatRunnerTest::shouldMatchPrompt()
{
    QFETCH(QString, query);
    QFETCH(QString, text);
    const QList<KRunner::QueryMatch> matches = launchQuery(query);
    QCOMPARE(matches.count(), 1);
    const QVariantMap data = matches.first().data().toMap();
    QCOMPARE(data.value(u"mode"_s).toString(), u"quickask"_s);
    const QString question = data.value(u"question"_s).toString();
    QVERIFY(question.endsWith(text));
    QVERIFY(question.size() > text.size());
}

void KAIChatRunnerTest::shouldNotMatch_data()
{
    QTest::addColumn<QString>("query");
    QTest::newRow("trigger-only") << u"ai"_s;
    QTest::newRow("trigger-space") << u"ask   "_s;
    QTest::newRow("prefix-of-word") << u"airbus"_s;
    QTest::newRow("prefix-of-word-2") << u"aide moi"_s;
    QTest::newRow("ask-inside") << u"task list"_s;
    QTest::newRow("ask-suffix") << u"basket"_s;
    QTest::newRow("not-at-start") << u"foo ai bar"_s;
}

void KAIChatRunnerTest::shouldNotMatch()
{
    QFETCH(QString, query);
    QVERIFY(launchQuery(query).isEmpty());
}

QTEST_MAIN(KAIChatRunnerTest)
#include "kaichatrunnertest.moc"
