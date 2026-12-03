/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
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

    KRunner::QueryMatch quickAskMatch(this);
    quickAskMatch.setCategoryRelevance(KRunner::QueryMatch::CategoryRelevance::High);
    quickAskMatch.setRelevance(1.0);
    quickAskMatch.setIconName(u"kaichat"_s);
    quickAskMatch.setText(i18nc("@info", "Ask KAIChat: %1", question));
    quickAskMatch.setSubtext(i18nc("@info", "Open the answer in Quick Ask"));
    quickAskMatch.setData(QVariantMap{{u"mode"_s, quickAskMode}, {u"question"_s, question}});

    KRunner::QueryMatch newChatMatch(this);
    newChatMatch.setCategoryRelevance(KRunner::QueryMatch::CategoryRelevance::High);
    newChatMatch.setRelevance(0.9);
    newChatMatch.setIconName(u"kaichat"_s);
    newChatMatch.setText(i18nc("@info", "Ask in a new KAIChat chat: %1", question));
    newChatMatch.setSubtext(i18nc("@info", "Open KAIChat main window"));
    newChatMatch.setData(QVariantMap{{u"mode"_s, newChatMode}, {u"question"_s, question}});

    context.addMatches({quickAskMatch, newChatMatch});
}

void KAIChatRunner::run(const KRunner::RunnerContext &context, const KRunner::QueryMatch &match)
{
    Q_UNUSED(context)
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
