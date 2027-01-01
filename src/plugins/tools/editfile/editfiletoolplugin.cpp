/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "editfiletoolplugin.h"
#include "directorytoolplugindialog.h"
#include "editfiletoolpluginjob.h"
#include "editfiletoolpluginwidget.h"
#include "editfiletoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
K_PLUGIN_CLASS_WITH_JSON(EditFileToolPlugin, "textautogeneratetext_editfileplugin.json")

using namespace Qt::Literals::StringLiterals;
EditFileToolPlugin::EditFileToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = "edit_file_tool"_ba;
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The file name, relative to the configured directory"));
        prop.setName(EditFileToolUtils::propertyFileName());
        mProperties.append(std::move(prop));
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The exact text to replace, it must occur exactly once in the file"));
        prop.setName(EditFileToolUtils::propertyOldText());
        mProperties.append(std::move(prop));
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The text to put in its place"));
        prop.setName(EditFileToolUtils::propertyNewText());
        mProperties.append(std::move(prop));
    }

    mRequired = {EditFileToolUtils::propertyFileName(), EditFileToolUtils::propertyOldText(), EditFileToolUtils::propertyNewText()};
}

EditFileToolPlugin::~EditFileToolPlugin() = default;

QString EditFileToolPlugin::displayName() const
{
    return i18n("Edit File");
}

QString EditFileToolPlugin::description() const
{
    return i18n("Use this tool to replace text in a local file");
}

void EditFileToolPlugin::showConfigureDialog(QWidget *parent)
{
    DirectoryToolPluginDialog dlg(this, new EditFileToolPluginWidget(this), parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *EditFileToolPlugin::callTool()
{
    return new EditFileToolPluginJob(this);
}

QString EditFileToolPlugin::iconName() const
{
    return u"document-edit"_s;
}

int EditFileToolPlugin::order() const
{
    return 32;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk EditFileToolPlugin::risk() const
{
    return TextToolRisk::Write;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory EditFileToolPlugin::toolCategory() const
{
    return TextToolCategory::File;
}
#endif

#include "editfiletoolplugin.moc"
#include "moc_editfiletoolplugin.cpp"
