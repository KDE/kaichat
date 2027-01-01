/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "listdirtoolpluginwidget.h"
#include "listdirtoolutils.h"
#include <KLocalizedString>
ListDirToolPluginWidget::ListDirToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : DirectoryToolPluginWidget(plugin,
                                i18nc("@label:textbox", "Root directory:"),
                                i18nc("@info:tooltip", "The model can only list files in this directory and its subdirectories"),
                                parent)
{
}

ListDirToolPluginWidget::~ListDirToolPluginWidget() = default;

void ListDirToolPluginWidget::load()
{
    setDirectory(ListDirToolUtils::rootDirectory());
}

void ListDirToolPluginWidget::save()
{
    ListDirToolUtils::setRootDirectory(directory());
}

#include "moc_listdirtoolpluginwidget.cpp"
