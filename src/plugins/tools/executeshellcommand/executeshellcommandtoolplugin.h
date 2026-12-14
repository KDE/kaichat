/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once
#include <QVariant>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
class ExecuteShellCommandToolPlugin : public TextAutoGenerateText::TextAutoGenerateTextToolPlugin
{
    Q_OBJECT
public:
    explicit ExecuteShellCommandToolPlugin(QObject *parent = nullptr, const QVariantList & = {});
    ~ExecuteShellCommandToolPlugin() override;

    [[nodiscard]] QString displayName() const override;
    [[nodiscard]] QString description() const override;

    void showConfigureDialog(QWidget *parent) override;

    [[nodiscard]] TextAutoGenerateText::TextAutoGenerateTextToolPluginJob *callTool() override;
    [[nodiscard]] QString iconName() const override;

    [[nodiscard]] int order() const override;
};
