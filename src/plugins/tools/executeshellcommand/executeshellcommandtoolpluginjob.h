/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#pragma once
#include <TextAutoGenerateText/TextAutoGenerateTextToolPluginJob>
class ExecuteShellCommandToolPluginJob : public TextAutoGenerateText::TextAutoGenerateTextToolPluginJob
{
    Q_OBJECT
public:
    explicit ExecuteShellCommandToolPluginJob(QObject *parent = nullptr);
    ~ExecuteShellCommandToolPluginJob() override;

    void start() override;
};
