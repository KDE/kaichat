/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include "directorytoolpluginwidget.h"
class WriteFileToolPluginWidget : public DirectoryToolPluginWidget
{
    Q_OBJECT
public:
    explicit WriteFileToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~WriteFileToolPluginWidget() override;

    void load() override;
    void save() override;
};
