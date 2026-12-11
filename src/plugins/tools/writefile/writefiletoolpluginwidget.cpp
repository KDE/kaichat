/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "writefiletoolpluginwidget.h"
#include "writefiletoolutils.h"
#include <KLocalizedString>
WriteFileToolPluginWidget::WriteFileToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : DirectoryToolPluginWidget(plugin,
                                i18nc("@label:textbox", "Output directory:"),
                                i18nc("@info:tooltip", "The model can only write files in this directory and its subdirectories"),
                                parent)
{
}

WriteFileToolPluginWidget::~WriteFileToolPluginWidget() = default;

void WriteFileToolPluginWidget::load()
{
    setDirectory(WriteFileToolUtils::outputDirectory());
}

void WriteFileToolPluginWidget::save()
{
    if (const QString dir = directory(); !dir.isEmpty()) {
        WriteFileToolUtils::setOutputDirectory(dir);
    }
}

#include "moc_writefiletoolpluginwidget.cpp"
