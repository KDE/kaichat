/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "listdirtoolplugin.h"
#include "directorytoolplugindialog.h"
#include "listdirtoolpluginjob.h"
#include "listdirtoolpluginwidget.h"
#include "listdirtoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
K_PLUGIN_CLASS_WITH_JSON(ListDirToolPlugin, "textautogeneratetext_listdirplugin.json")

using namespace Qt::Literals::StringLiterals;
ListDirToolPlugin::ListDirToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = "list_dir_tool"_ba;
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The directory to list, relative to the configured root directory. Empty means the root directory"));
        prop.setName(ListDirToolUtils::propertyDirectory());
        mProperties.append(std::move(prop));
    }
}

ListDirToolPlugin::~ListDirToolPlugin() = default;

QString ListDirToolPlugin::displayName() const
{
    return i18n("List Directory");
}

QString ListDirToolPlugin::description() const
{
    return i18n("Use this tool to list the files of a local directory");
}

void ListDirToolPlugin::showConfigureDialog(QWidget *parent)
{
    DirectoryToolPluginDialog dlg(this, new ListDirToolPluginWidget(this), parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *ListDirToolPlugin::callTool()
{
    return new ListDirToolPluginJob(this);
}

QString ListDirToolPlugin::iconName() const
{
    return u"folder-open"_s;
}

int ListDirToolPlugin::order() const
{
    return 35;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk ListDirToolPlugin::risk() const
{
    return TextToolRisk::ReadOnly;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory ListDirToolPlugin::toolCategory() const
{
    return TextToolCategory::File;
}
#endif

#include "listdirtoolplugin.moc"
#include "moc_listdirtoolplugin.cpp"
