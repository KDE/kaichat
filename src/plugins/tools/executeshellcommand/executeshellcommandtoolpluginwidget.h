/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include "directorytoolpluginwidget.h"
class ExecuteShellCommandToolPluginWidget : public DirectoryToolPluginWidget
{
    Q_OBJECT
public:
    explicit ExecuteShellCommandToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~ExecuteShellCommandToolPluginWidget() override;

    void load() override;
    void save() override;
};
