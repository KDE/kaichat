/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "writefiletoolplugin.h"
#include "directorytoolplugindialog.h"
#include "writefiletoolpluginjob.h"
#include "writefiletoolpluginwidget.h"
#include "writefiletoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
K_PLUGIN_CLASS_WITH_JSON(WriteFileToolPlugin, "textautogeneratetext_writefileplugin.json")

using namespace Qt::Literals::StringLiterals;
WriteFileToolPlugin::WriteFileToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = "write_file_tool"_ba;
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The file name, relative to the configured output directory"));
        prop.setName(WriteFileToolUtils::propertyFileName());
        mProperties.append(std::move(prop));
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The text to write in the file"));
        prop.setName(WriteFileToolUtils::propertyContent());
        mProperties.append(std::move(prop));
    }

    mRequired = {WriteFileToolUtils::propertyFileName(), WriteFileToolUtils::propertyContent()};
}

WriteFileToolPlugin::~WriteFileToolPlugin() = default;

QString WriteFileToolPlugin::displayName() const
{
    return i18n("Write File");
}

QString WriteFileToolPlugin::description() const
{
    return i18n("Use this tool to write text in a local file");
}

void WriteFileToolPlugin::showConfigureDialog(QWidget *parent)
{
    DirectoryToolPluginDialog dlg(this, new WriteFileToolPluginWidget(this), parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *WriteFileToolPlugin::callTool()
{
    return new WriteFileToolPluginJob(this);
}

QString WriteFileToolPlugin::iconName() const
{
    return u"document-save"_s;
}

int WriteFileToolPlugin::order() const
{
    return 30;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk WriteFileToolPlugin::risk() const
{
    return TextToolRisk::Write;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory WriteFileToolPlugin::toolCategory() const
{
    return TextToolCategory::File;
}
#endif

#include "moc_writefiletoolplugin.cpp"
#include "writefiletoolplugin.moc"
