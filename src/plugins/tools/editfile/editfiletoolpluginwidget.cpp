/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "editfiletoolpluginwidget.h"
#include "editfiletoolutils.h"
#include <KLocalizedString>
EditFileToolPluginWidget::EditFileToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : DirectoryToolPluginWidget(plugin,
                                i18nc("@label:textbox", "Directory:"),
                                i18nc("@info:tooltip", "The model can only edit files in this directory and its subdirectories"),
                                parent)
{
}

EditFileToolPluginWidget::~EditFileToolPluginWidget() = default;

void EditFileToolPluginWidget::load()
{
    setDirectory(EditFileToolUtils::outputDirectory());
}

void EditFileToolPluginWidget::save()
{
    EditFileToolUtils::setOutputDirectory(directory());
}

#include "moc_editfiletoolpluginwidget.cpp"
