/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "readfiletoolpluginwidget.h"
#include "readfiletoolutils.h"
#include <KLocalizedString>
ReadFileToolPluginWidget::ReadFileToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : DirectoryToolPluginWidget(plugin,
                                i18nc("@label:textbox", "Root directory:"),
                                i18nc("@info:tooltip", "The model can only read files in this directory and its subdirectories"),
                                parent)
{
}

ReadFileToolPluginWidget::~ReadFileToolPluginWidget() = default;

void ReadFileToolPluginWidget::load()
{
    setDirectory(ReadFileToolUtils::rootDirectory());
}

void ReadFileToolPluginWidget::save()
{
    ReadFileToolUtils::setRootDirectory(directory());
}

#include "moc_readfiletoolpluginwidget.cpp"
