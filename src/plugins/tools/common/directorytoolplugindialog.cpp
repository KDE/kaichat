/*
  SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "directorytoolplugindialog.h"
#include "directorytoolpluginwidget.h"
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
DirectoryToolPluginDialog::DirectoryToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin,
                                                     DirectoryToolPluginWidget *widget,
                                                     QWidget *parent)
    : QDialog(parent)
    , mDirectoryToolPluginWidget(widget)
{
    setWindowTitle(plugin->displayName());

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mDirectoryToolPluginWidget->setObjectName(u"mDirectoryToolPluginWidget"_s);
    mainLayout->addWidget(mDirectoryToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::accepted, this, [this]() {
        mDirectoryToolPluginWidget->save();
        accept();
    });
    connect(button, &QDialogButtonBox::rejected, this, &DirectoryToolPluginDialog::reject);
    mDirectoryToolPluginWidget->load();
}

DirectoryToolPluginDialog::~DirectoryToolPluginDialog() = default;

#include "moc_directorytoolplugindialog.cpp"
