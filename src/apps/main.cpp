/*
 * SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "config-kaichat.h"
#include "kaichatcommandlineparser.h"
#include "textautogeneratetext/textautogeneratetextglobalconfig.h"

#include "kaichatmainwindow.h"
#include "kaichatutils.h"
#include <KConfigGroup>
#include <KCrash>
#include <KLocalizedString>
#include <KSharedConfig>
#include <QApplication>
#include <QCommandLineParser>
#include <QPointer>
#include <QTextStream>
#include <QTimer>
#include <TextAutoGenerateText/TextAutoGenerateManager>
#include <TextAutoGenerateText/TextAutoGeneratePluginTextManager>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPluginManager>
#include <TextAutoGenerateText/TextAutoGenerateTextUtils>
#include <iostream>

#include <KAboutData>
#include <QIcon>

#include <KIconTheme>

#include <KStyleManager>

#if HAVE_KUSERFEEDBACK
#include "userfeedback/kaichatuserfeedbackprovider.h"
#endif

#if WITH_DBUS
#include "kaichatadaptor.h"
#include <KDBusService>
#else
#include <KWindowSystem>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QWindow>
#include <kdsingleapplication.h>
#if !defined(Q_OS_WIN) && !defined(Q_OS_MACOS) && !defined(Q_OS_HAIKU)
#include <private/qtx11extras_p.h>
#endif
#endif

// signal handler for SIGINT & SIGTERM
#ifdef Q_OS_UNIX
#include <KSignalHandler>
#include <signal.h>
#include <unistd.h>
#endif

using namespace Qt::Literals::StringLiterals;
int main(int argc, char *argv[])
{
    KIconTheme::initTheme();
    QApplication app(argc, argv);
    app.setWindowIcon(QIcon(u":/kaichat/kaichat.svg"_s));
    app.setDesktopFileName(u"org.kde.kaichat"_s);

    KStyleManager::initStyle();
#if !WITH_DBUS
    KDSingleApplication sapp;
#endif
    KLocalizedString::setApplicationDomain("kaichat"_ba);

    KAboutData aboutData = KAboutData::fromAppStreamForApplication();
    aboutData.setCopyrightStatement(i18n("Copyright © 2025-2026 Laurent Montel"));
    aboutData.setVersion(KAICHAT_VERSION);
    aboutData.setComponentName(u"kaichat"_s);

    aboutData.addAuthor(i18nc("@info:credit", "Laurent Montel"), i18n("Maintainer"), u"montel@kde.org"_s);
    aboutData.setOrganizationDomain("kde.org"_ba);
    aboutData.setProductName("kaichat"_ba);
    aboutData.setProgramLogo(QIcon(u":/kaichat/kaichat.svg"_s));

    KAboutData::setApplicationData(aboutData);

    KCrash::initialize();
    QCommandLineParser parser;

    KAIChatCommandLineParser commandLineParser(&parser);

    aboutData.setupCommandLine(&parser);
    parser.process(app);
    aboutData.processCommandLine(&parser);

#if HAVE_KUSERFEEDBACK
    if (parser.isSet(KAIChatCommandLineParser::optionParserFromEnum(KAIChatCommandLineParser::OptionParser::FeedBack))) {
        KAIChatUserFeedbackProvider userFeedback;
        QTextStream(stdout) << userFeedback.describeDataSources() << '\n';
        return 0;
    }
#endif

    if (parser.isSet(KAIChatCommandLineParser::optionParserFromEnum(KAIChatCommandLineParser::OptionParser::ListInstances))) {
        const KSharedConfig::Ptr config = KSharedConfig::openConfig(TextAutoGenerateText::TextAutoGenerateTextUtils::instanceConfigFileName());
        const QStringList lst = TextAutoGenerateText::TextAutoGenerateTextUtils::instancesList(config);
        QTextStream out(stdout);
        out << i18n("The following instances are available:") << '\n';
        for (const QString &instanceName : lst) {
            const KConfigGroup grp = config->group(instanceName);
            const QString name = grp.readEntry("Name");
            const QString pluginIdentifier = grp.readEntry("pluginIdentifier");
            out << "   " << name << " (" << pluginIdentifier << ")" << '\n';
        }
        return 0;
    }

    if (parser.isSet(KAIChatCommandLineParser::optionParserFromEnum(KAIChatCommandLineParser::OptionParser::ListChats))) {
        const TextAutoGenerateText::TextAutoGenerateManager manager;
        const QStringList lst = manager.chatsList();
        QTextStream out(stdout);
        out << i18n("List of Chats:") << '\n';
        for (const QString &chatTitle : lst) {
            out << "   " << chatTitle << '\n';
        }
        return 0;
    }

    if (parser.isSet(KAIChatCommandLineParser::optionParserFromEnum(KAIChatCommandLineParser::OptionParser::QuickAsk))) {
        KAIChatUtils::createQuickAsk(KAIChatCommandLineParser::askMessageInfo(&parser));
        return 0;
    }

    if (parser.isSet(KAIChatCommandLineParser::optionParserFromEnum(KAIChatCommandLineParser::OptionParser::PluginInfo))) {
        QTextStream out(stdout);
        out << i18n("Plugins:") << "\n\n";
        out << TextAutoGenerateText::TextAutoGeneratePluginTextManager::self()->generatePluginsInformation() << '\n';
        out << TextAutoGenerateText::TextAutoGenerateTextToolPluginManager::self()->generatePluginsInformation() << '\n';
        return 0;
    }

    if (TextAutoGenerateText::TextAutogenerateTextGlobalConfig::self()->useCustomFont()) {
        qApp->setFont(TextAutoGenerateText::TextAutogenerateTextGlobalConfig::self()->generalFont());
    }

#if WITH_DBUS
    const bool replace = parser.isSet(KAIChatCommandLineParser::optionParserFromEnum(KAIChatCommandLineParser::OptionParser::Replace));
    KDBusService service(KDBusService::Unique | (replace ? KDBusService::Replace : KDBusService::StartupOptions{}));
#else
    if (!sapp.isPrimaryInstance()) {
        QJsonDocument doc;

        QJsonObject obj;
        obj[QLatin1String("working_dir")] = QDir::currentPath();
        obj[QLatin1String("args")] = QJsonArray::fromStringList(app.arguments());
#if !defined(Q_OS_WIN) && !defined(Q_OS_MACOS) && !defined(Q_OS_HAIKU)
        if (KWindowSystem::isPlatformWayland()) {
            obj[QLatin1String("xdg_activation_token")] = qEnvironmentVariable("XDG_ACTIVATION_TOKEN");
        } else if (KWindowSystem::isPlatformX11()) {
            obj[QLatin1String("startup_id")] = QString::fromUtf8(QX11Info::nextStartupId());
        }
#endif

        doc.setObject(obj);

        sapp.sendMessage(doc.toJson(QJsonDocument::Compact));
        return 0;
    }
#endif
    TextAutoGenerateText::TextAutoGenerateManager manager;
#if WITH_DBUS
    new KAIChatAdaptor(&manager, &app);
#endif
    QPointer<KAIChatMainWindow> mw{new KAIChatMainWindow(aboutData.releases(), &manager)};
#if WITH_DBUS
    QObject::connect(&service, &KDBusService::activateRequested, mw, &KAIChatMainWindow::slotActivateRequested);
#else
    QApplication::connect(&sapp, &KDSingleApplication::messageReceived, &app, [mw](const QByteArray &messageData) {
        const QJsonDocument doc = QJsonDocument::fromJson(messageData);
        const QJsonObject message = doc.object();

#if !defined(Q_OS_WIN) && !defined(Q_OS_MACOS) && !defined(Q_OS_HAIKU)
        if (KWindowSystem::isPlatformWayland()) {
            qputenv("XDG_ACTIVATION_TOKEN", message[QLatin1String("xdg_activation_token")].toString().toUtf8());
        } else if (KWindowSystem::isPlatformX11()) {
            QX11Info::setNextStartupId(message[QLatin1String("startup_id")].toString().toUtf8());
        }
#endif
        QStringList arguments;

        const auto argumentsJson = message[QLatin1String("args")].toArray();
        for (const QJsonValue &val : argumentsJson) {
            arguments << val.toString();
        }

        mw->slotActivateRequested(arguments, message[QLatin1String("working_dir")].toString());
    });
#endif
    mw->parseCommandLine(&parser);

#ifdef Q_OS_UNIX
    /**
     * Set up signal handler for SIGINT and SIGTERM
     */
    KSignalHandler::self()->watchSignal(SIGINT);
    KSignalHandler::self()->watchSignal(SIGTERM);
    QObject::connect(KSignalHandler::self(), &KSignalHandler::signalReceived, &app, [mw](int signal) {
        if (signal == SIGINT || signal == SIGTERM) {
            if (!mw->hasChatInProgress()) {
                mw->close();
            } else {
                printf("Don't close during an active chat...\n");
            }
        }
    });
#endif

    mw->show();
    if (parser.isSet(KAIChatCommandLineParser::optionParserFromEnum(KAIChatCommandLineParser::OptionParser::SelfTest))) {
        QTimer::singleShot(std::chrono::milliseconds(250), &app, [mw, &app]() {
            delete mw;
            app.quit();
        });
    }

    const int val = app.exec();
    delete mw;
    return val;
}
