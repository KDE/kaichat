/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "searchfiletoolplugin.h"
#include "directorytoolplugindialog.h"
#include "searchfiletoolpluginjob.h"
#include "searchfiletoolpluginwidget.h"
#include "searchfiletoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
K_PLUGIN_CLASS_WITH_JSON(SearchFileToolPlugin, "textautogeneratetext_searchfileplugin.json")

using namespace Qt::Literals::StringLiterals;
SearchFileToolPlugin::SearchFileToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = "search_file_tool"_ba;
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The file name or wildcard pattern to search (for example \"*.cpp\")"));
        prop.setName(SearchFileToolUtils::propertyPattern());
        mProperties.append(std::move(prop));
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The directory where to search"));
        prop.setName(SearchFileToolUtils::propertyRootDirectory());
        mProperties.append(std::move(prop));
    }

    mRequired = {SearchFileToolUtils::propertyPattern()};
}

SearchFileToolPlugin::~SearchFileToolPlugin() = default;

QString SearchFileToolPlugin::displayName() const
{
    return i18n("Search File");
}

QString SearchFileToolPlugin::description() const
{
    return i18n("Use this tool to search local files by name");
}

void SearchFileToolPlugin::showConfigureDialog(QWidget *parent)
{
    DirectoryToolPluginDialog dlg(this, new SearchFileToolPluginWidget(this), parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *SearchFileToolPlugin::callTool()
{
    return new SearchFileToolPluginJob(this);
}

QString SearchFileToolPlugin::iconName() const
{
    return u"document-open-folder"_s;
}

int SearchFileToolPlugin::order() const
{
    return 25;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk SearchFileToolPlugin::risk() const
{
    return TextToolRisk::ReadOnly;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory SearchFileToolPlugin::toolCategory() const
{
    return TextToolCategory::File;
}
#endif

#include "moc_searchfiletoolplugin.cpp"
#include "searchfiletoolplugin.moc"
