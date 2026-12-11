/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "writefiletoolplugindialog.h"
#include "writefiletoolpluginwidget.h"
#include <KLocalizedString>
#include <QDialogButtonBox>
#include <QVBoxLayout>
#include <TextAutoGenerateText/TextAutoGenerateTextToolPlugin>
using namespace Qt::Literals::StringLiterals;
WriteFileToolPluginDialog::WriteFileToolPluginDialog(TextAutoGenerateText::TextAutoGenerateTextToolPlugin *plugin, QWidget *parent)
    : QDialog(parent)
    , mWriteFileToolPluginWidget(new WriteFileToolPluginWidget(plugin, this))
{
    setWindowTitle(plugin ? plugin->displayName() : i18n("Configure Write File Tool"));

    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mWriteFileToolPluginWidget->setObjectName(u"mWriteFileToolPluginWidget"_s);
    mainLayout->addWidget(mWriteFileToolPluginWidget);

    auto button = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    button->setObjectName(u"button"_s);
    mainLayout->addWidget(button);
    connect(button, &QDialogButtonBox::accepted, this, [this]() {
        mWriteFileToolPluginWidget->save();
        accept();
    });
    connect(button, &QDialogButtonBox::rejected, this, &WriteFileToolPluginDialog::reject);
    mWriteFileToolPluginWidget->load();
}

WriteFileToolPluginDialog::~WriteFileToolPluginDialog() = default;

#include "moc_writefiletoolplugindialog.cpp"
