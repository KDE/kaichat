/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kaichatrunner.h"
#include "kaichat_runner_debug.h"

#include <KIO/CommandLauncherJob>
#include <KLocalizedString>
#include <KNotificationJobUiDelegate>
#include <QVariantMap>

K_PLUGIN_CLASS_WITH_JSON(KAIChatRunner, "plasma-krunner-kaichat.json")
using namespace Qt::Literals::StringLiterals;

namespace
{
constexpr qsizetype maxChatTitleLength = 40;
const auto quickAskMode = u"quickask"_s;
const auto newChatMode = u"newchat"_s;
constexpr QStringView summarizePrefix = u"summarize";
constexpr QStringView explainPrefix = u"explain";
constexpr QStringView translatePrefix = u"translate";
constexpr QStringView fixitPrefix = u"fixit";

// Return the text following "prefix " (case insensitive), or an empty string when the query does not start with it
[[nodiscard]] QString textAfterPrefix(const QString &question, QStringView prefix)
{
    if (question.size() <= prefix.size() || !question.startsWith(prefix, Qt::CaseInsensitive) || !question.at(prefix.size()).isSpace()) {
        return {};
    }
    return question.mid(prefix.size()).trimmed();
}
}

KAIChatRunner::KAIChatRunner(QObject *parent, const KPluginMetaData &metaData)
    : AbstractRunner(parent, metaData)
    , mQueryRegularExpression(u"^(?:ai|ask)\\s+(\\S.*)$"_s, QRegularExpression::CaseInsensitiveOption)
{
    setObjectName(u"KAIChatRunner"_s);
    setMatchRegex(QRegularExpression(u"^(?:ai|ask)\\s+\\S"_s, QRegularExpression::CaseInsensitiveOption));
    setMinLetterCount(4);
}

KAIChatRunner::~KAIChatRunner() = default;

void KAIChatRunner::match(KRunner::RunnerContext &context)
{
    const QRegularExpressionMatch queryMatch = mQueryRegularExpression.match(context.query());
    if (!queryMatch.hasMatch()) {
        return;
    }
    const QString question = queryMatch.captured(1).trimmed();
    if (question.isEmpty()) {
        return;
    }

    const auto createQuickAskMatch = [this](const QString &text, const QString &subText, const QString &message) {
        KRunner::QueryMatch quickAskMatch(this);
        quickAskMatch.setCategoryRelevance(KRunner::QueryMatch::CategoryRelevance::High);
        quickAskMatch.setRelevance(1.0);
        quickAskMatch.setIconName(u"kaichat"_s);
        quickAskMatch.setText(text);
        quickAskMatch.setSubtext(subText);
        quickAskMatch.setData(QVariantMap{{u"mode"_s, quickAskMode}, {u"question"_s, message}});
        return quickAskMatch;
    };

    if (const QString text = textAfterPrefix(question, summarizePrefix); !text.isEmpty()) {
        context.addMatch(createQuickAskMatch(i18nc("@info", "Summarize: %1", text),
                                             i18nc("@info", "Summarize the text in Quick Ask"),
                                             i18nc("@info Question sent to the AI model", "Summarize this text:\n\n%1", text)));
        return;
    }
    if (const QString text = textAfterPrefix(question, explainPrefix); !text.isEmpty()) {
        context.addMatch(createQuickAskMatch(i18nc("@info", "Explain: %1", text),
                                             i18nc("@info", "Explain the code in Quick Ask"),
                                             i18nc("@info Question sent to the AI model", "Explain what this code does:\n\n%1", text)));
        return;
    }
    if (const QString text = textAfterPrefix(question, translatePrefix); !text.isEmpty()) {
        const QString language = QLocale::languageToString(QLocale().language());
        context.addMatch(createQuickAskMatch(i18nc("@info", "Translate this text into %2: %1", text, language),
                                             i18nc("@info", "Translate this text in Quick Ask"),
                                             i18nc("@info Question sent to the AI model", "Translate this text into %2:\n\n %1", text, language)));
        return;
    }
    if (const QString text = textAfterPrefix(question, fixitPrefix); !text.isEmpty()) {
        context.addMatch(createQuickAskMatch(i18nc("@info", "Fix: %1", text),
                                             i18nc("@info", "Correct the spelling and grammar of this text"),
                                             i18nc("@info Question sent to the AI model", "Correct the spelling and grammar of this text:\n\n%1", text)));
        return;
    }

    const KRunner::QueryMatch quickAskMatch =
        createQuickAskMatch(i18nc("@info", "Ask KAIChat: %1", question), i18nc("@info", "Open the answer in Quick Ask"), question);

    KRunner::QueryMatch newChatMatch(this);
    newChatMatch.setCategoryRelevance(KRunner::QueryMatch::CategoryRelevance::High);
    newChatMatch.setRelevance(0.9);
    newChatMatch.setIconName(u"kaichat"_s);
    newChatMatch.setText(i18nc("@info", "Ask in a new KAIChat chat: %1", question));
    newChatMatch.setSubtext(i18nc("@info", "Open KAIChat main window"));
    newChatMatch.setData(QVariantMap{{u"mode"_s, newChatMode}, {u"question"_s, question}});

    context.addMatches({quickAskMatch, newChatMatch});
}

void KAIChatRunner::run([[maybe_unused]] const KRunner::RunnerContext &context, const KRunner::QueryMatch &match)
{
    const QVariantMap data = match.data().toMap();
    const QString question = data.value(u"question"_s).toString();
    if (question.isEmpty()) {
        return;
    }
    QStringList args;
    if (data.value(u"mode"_s).toString() == newChatMode) {
        QString title = question;
        if (title.size() > maxChatTitleLength) {
            title = title.left(maxChatTitleLength - 1).trimmed() + u'…';
        }
        args << u"--new-chat"_s << title;
    } else {
        args << u"--quick-ask"_s;
    }
    args << u"--ask-message"_s << question;

    qCDebug(KAICHAT_KRUNNER_LOG) << "Launch kaichat with arguments" << args;
    auto job = new KIO::CommandLauncherJob(u"kaichat"_s, args);
    job->setDesktopName(u"org.kde.kaichat"_s);
    job->setUiDelegate(new KNotificationJobUiDelegate(KJobUiDelegate::AutoHandlingEnabled));
    job->start();
}

#include "kaichatrunner.moc"
#include "moc_kaichatrunner.cpp"
