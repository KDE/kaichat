/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "ripgreptoolplugin.h"
#include "directorytoolplugindialog.h"
#include "ripgreptoolpluginjob.h"
#include "ripgreptoolpluginwidget.h"
#include "ripgreptoolutils.h"
#include <KLocalizedString>
#include <KPluginFactory>
#include <TextAddonsWidgets/ExecutableUtils>
K_PLUGIN_CLASS_WITH_JSON(RipgrepToolPlugin, "textautogeneratetext_ripgrepplugin.json")

using namespace Qt::Literals::StringLiterals;
RipgrepToolPlugin::RipgrepToolPlugin(QObject *parent, const QVariantList &)
    : TextAutoGenerateTextToolPlugin{parent}
{
    mToolNameId = "search_text_tool"_ba;
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The text to search"));
        prop.setName(RipgrepToolUtils::propertyPattern());
        mProperties.append(std::move(prop));
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("The directory where to search (default: configured root directory)"));
        prop.setName(RipgrepToolUtils::propertyRootDirectory());
        mProperties.append(std::move(prop));
    }
    {
        TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty prop;
        prop.setDescription(kli18n("Execute the search case sensitively. (default is true)"));
        prop.setName(RipgrepToolUtils::propertyCaseSensitive());
        prop.setPropertyType(TextAutoGenerateText::TextAutoGenerateTextToolPluginProperty::PropertyType::Boolean);
        mProperties.append(std::move(prop));
    }

    mRequired = {RipgrepToolUtils::propertyPattern()};
}

RipgrepToolPlugin::~RipgrepToolPlugin() = default;

QString RipgrepToolPlugin::displayName() const
{
    return i18n("Search Text");
}

QString RipgrepToolPlugin::description() const
{
    return i18n("Use this tool to search text in local files");
}

void RipgrepToolPlugin::showConfigureDialog(QWidget *parent)
{
    DirectoryToolPluginDialog dlg(this, new RipgrepToolPluginWidget(this), parent);
    dlg.exec();
}

TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *RipgrepToolPlugin::callTool()
{
    return new RipgrepToolPluginJob(this);
}

QString RipgrepToolPlugin::iconName() const
{
    return u"edit-find"_s;
}

int RipgrepToolPlugin::order() const
{
    return 20;
}

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 60)
bool RipgrepToolPlugin::isAvailable() const
{
    return TextAddonsWidgets::ExecutableUtils::executableFound(u"rg"_s);
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 61)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolRisk RipgrepToolPlugin::risk() const
{
    return TextToolRisk::ReadOnly;
}
#endif

#if TEXTAUTOGENERATETEXT_VERSION >= QT_VERSION_CHECK(2, 3, 63)
TextAutoGenerateText::TextAutoGenerateTextToolPlugin::TextToolCategory RipgrepToolPlugin::toolCategory() const
{
    return TextToolCategory::File;
}
#endif

#include "moc_ripgreptoolplugin.cpp"
#include "ripgreptoolplugin.moc"
