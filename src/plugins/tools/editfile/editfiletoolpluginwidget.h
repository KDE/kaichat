/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include "directorytoolpluginwidget.h"
class EditFileToolPluginWidget : public DirectoryToolPluginWidget
{
    Q_OBJECT
public:
    explicit EditFileToolPluginWidget(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~EditFileToolPluginWidget() override;

    void load() override;
    void save() override;
};
