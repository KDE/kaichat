/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "executeshellcommandtoolplugindialog.h"
#include "executeshellcommandtoolpluginwidget.h"
#include <KLocalizedString>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
ExecuteShellCommandToolPluginDialog::ExecuteShellCommandToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QDialog(parent)
    , mExecuteShellCommandToolPluginWidget(new ExecuteShellCommandToolPluginWidget(plugin, this))
{
    setWindowTitle(plugin ? plugin->displayName() : i18n("Configure Execute Shell Command Tool"));

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mExecuteShellCommandToolPluginWidget->setObjectName(u"mExecuteShellCommandToolPluginWidget"_s);
    mainLayout->addWidget(mExecuteShellCommandToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::accepted, this, [this]() {
        mExecuteShellCommandToolPluginWidget->save();
        accept();
    });
    connect(button, &QDialogButtonBox::rejected, this, &ExecuteShellCommandToolPluginDialog::reject);
    mExecuteShellCommandToolPluginWidget->load();
}

ExecuteShellCommandToolPluginDialog::~ExecuteShellCommandToolPluginDialog() = default;

#include "moc_executeshellcommandtoolplugindialog.cpp"
