/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "listdirtoolplugindialog.h"
#include "listdirtoolpluginwidget.h"
#include <KLocalizedString>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
ListDirToolPluginDialog::ListDirToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QDialog(parent)
    , mListDirToolPluginWidget(new ListDirToolPluginWidget(plugin, this))
{
    setWindowTitle(plugin ? plugin->displayName() : i18n("Configure List Directory Tool"));

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mListDirToolPluginWidget->setObjectName(u"mListDirToolPluginWidget"_s);
    mainLayout->addWidget(mListDirToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::accepted, this, [this]() {
        mListDirToolPluginWidget->save();
        accept();
    });
    connect(button, &QDialogButtonBox::rejected, this, &ListDirToolPluginDialog::reject);
    mListDirToolPluginWidget->load();
}

ListDirToolPluginDialog::~ListDirToolPluginDialog() = default;

#include "moc_listdirtoolplugindialog.cpp"
