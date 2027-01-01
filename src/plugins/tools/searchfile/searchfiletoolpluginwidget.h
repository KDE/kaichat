/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include "directorytoolpluginwidget.h"
namespace TextAutoGenerateText
{
class TextAutoGenerateToolPluginConfigureWidget;
class TextAutoGenerateTextToolPlugin;
}
class SearchFileToolPluginWidget : public DirectoryToolPluginWidget
{
    Q_OBJECT
public:
    explicit SearchFileToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~SearchFileToolPluginWidget() override;

    void load() override;
    void save() override;
};
