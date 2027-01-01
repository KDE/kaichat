/*
   SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include <QWidget>
namespace TextAutoGenerateText
{
class TextAutoGenerateTextConfigureMcpServersWidget;
class TextAutoGenerateManager;
}
class KAIChatConfigureMcpServersWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KAIChatConfigureMcpServersWidget(TextAutoGenerateText::TextAutoGenerateManager *manager, QWidget *parent = nullptr);
    ~KAIChatConfigureMcpServersWidget() override;

    void save();
    void load();
    void restoreToDefaults();

private:
    TextAutoGenerateText::TextAutoGenerateTextConfigureMcpServersWidget *const mConfigureMcpServersWidget;
};
