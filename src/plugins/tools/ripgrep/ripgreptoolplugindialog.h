/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <QDialog>
namespace TextAutoGenerateText
{
class TextAutoGenerateTextToolPlugin;
}
class RipgrepToolPluginWidget;
class RipgrepToolPluginDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RipgrepToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent = nullptr);
    ~RipgrepToolPluginDialog() override;

private:
    RipgrepToolPluginWidget *const mRipgrepToolPluginWidget;
};
