/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "readfiletoolplugin.h"
#include "directorytoolplugindialog.h"
#include "readfiletoolpluginjob.h"
#include "readfiletoolpluginwidget.h"
#include "readfiletoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
K_PLUGIN_CLASS_WITH_JSON(ReadFileToolPlugin, "textautogeneratetext_readfileplugin.json")

using namespace Qt::Literals::StringLiterals;
ReadFileToolPlugin::ReadFileToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = "read_file_tool"_ba;
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The file name, relative to the configured root directory"));
        prop.setName(ReadFileToolUtils::propertyFileName());
        mProperties.append(std::move(prop));
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The first line to read, counted from 1. (default is 1)"));
        prop.setName(ReadFileToolUtils::propertyOffset());
        prop.setPropertyType(TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty::PropertyType::Integer);
        mProperties.append(std::move(prop));
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The maximum number of lines to read. (default is 1000)"));
        prop.setName(ReadFileToolUtils::propertyLimit());
        prop.setPropertyType(TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty::PropertyType::Integer);
        mProperties.append(std::move(prop));
    }

    mRequired = {ReadFileToolUtils::propertyFileName()};
}

ReadFileToolPlugin::~ReadFileToolPlugin() = default;

QString ReadFileToolPlugin::displayName() const
{
    return i18n("Read File");
}

QString ReadFileToolPlugin::description() const
{
    return i18n("Use this tool to read the content of a local text file");
}

void ReadFileToolPlugin::showConfigureDialog(QWidget *parent)
{
    DirectoryToolPluginDialog dlg(this, new ReadFileToolPluginWidget(this), parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *ReadFileToolPlugin::callTool()
{
    return new ReadFileToolPluginJob(this);
}

QString ReadFileToolPlugin::iconName() const
{
    return u"document-open"_s;
}

int ReadFileToolPlugin::order() const
{
    return 28;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk ReadFileToolPlugin::risk() const
{
    return TextToolRisk::ReadOnly;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory ReadFileToolPlugin::toolCategory() const
{
    return TextToolCategory::File;
}
#endif

#include "moc_readfiletoolplugin.cpp"
#include "readfiletoolplugin.moc"
