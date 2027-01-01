/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include "directorytoolpluginwidget.h"
class ListDirToolPluginWidget : public DirectoryToolPluginWidget
{
    Q_OBJECT
public:
    explicit ListDirToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~ListDirToolPluginWidget() override;

    void load() override;
    void save() override;
};
