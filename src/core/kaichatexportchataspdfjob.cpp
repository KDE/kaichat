/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kaichatexportchataspdfjob.h"

#include "kaichat_core_debug.h"
#include <KLocalizedString>
#include <QPageLayout>
#include <QPageSize>
#include <QPainter>
#include <QPdfWriter>
#include <QTextDocument>

using namespace Qt::Literals::StringLiterals;
KAIChatExportChatAsPdfJob::KAIChatExportChatAsPdfJob(QObject *parent)
    : TextAutoGenerateText::TextAutoGenerateExportChatBaseJob{parent}
{
}

KAIChatExportChatAsPdfJob::~KAIChatExportChatAsPdfJob() = default;

QString KAIChatExportChatAsPdfJob::fileFilter()
{
    return u"%1 (*.pdf)"_s.arg(i18n("Pdf"));
}

void KAIChatExportChatAsPdfJob::exportChat()
{
    QPdfWriter writer(mInfo.filename);
    writer.setPageSize(QPageSize::A4);
    writer.setPageOrientation(QPageLayout::Portrait);
    writer.setPageMargins(QMarginsF(10, 10, 10, 10), QPageLayout::Millimeter);
    writer.setResolution(300); // High DPI for quality
    writer.setTitle(mInfo.chatTitle);
    writer.setCreator(u"KAIChat PDF Generator"_s);

    // setResolution(300) means the QPainter coordinate space is in 300-DPI dots.
    // Convert the paint area from mm to dots at the writer's resolution so the
    // document fills the full page.
    const QSizeF paintMM = writer.pageLayout().paintRect(QPageLayout::Millimeter).size();
    const double dotsPerMM = writer.resolution() / 25.4;
    const QSizeF pageSize(paintMM.width() * dotsPerMM, paintMM.height() * dotsPerMM);

    QTextDocument doc;
    doc.setPageSize(pageSize);
    QFont f;
    f.setPointSize(24);
    doc.setDefaultFont(f);
    QString txt = u"<h1><b>%1</b></h1>"_s.arg(mInfo.chatTitle.toHtmlEscaped()) + u"<br/>"_s;
    const QString senderStr = u"<h2><b>%1</b></h2>"_s;
    for (const auto &message : std::as_const(mInfo.listMessages)) {
        switch (message.sender()) {
        case TextAutoGenerateText::TextAutoGenerateMessage::Sender::Unknown:
            qCWarning(KAICHAT_CORE_LOG) << "Sender invalid";
            continue;
        case TextAutoGenerateText::TextAutoGenerateMessage::Sender::User:
            txt += senderStr.arg(i18n("User"));
            break;
        case TextAutoGenerateText::TextAutoGenerateMessage::Sender::Assistant:
            txt += senderStr.arg(i18n("Assistant"));
            break;
        case TextAutoGenerateText::TextAutoGenerateMessage::Sender::System:
            txt += senderStr.arg(i18n("System"));
            break;
        case TextAutoGenerateText::TextAutoGenerateMessage::Sender::Tool:
            txt += senderStr.arg(i18n("Tool"));
            break;
        }

        txt += message.htmlGenerated();
        txt += u"<br/>";
    }
    doc.setHtml(txt);

    // Render document to PDF, page by page
    QPainter painter(&writer);
    if (!painter.isActive()) {
        Q_EMIT exportFailed(i18n("Failed to open file for writing: %1", mInfo.filename));
        qCWarning(KAICHAT_CORE_LOG) << "Impossible to open file " << mInfo.filename;
        deleteLater();
        return;
    }
    const QRectF pageRect(QPointF(0, 0), pageSize);
    double pageTop = 0;
    bool firstPage = true;
    while (pageTop < doc.size().height()) {
        if (!firstPage) {
            writer.newPage();
        }
        firstPage = false;
        painter.save();
        painter.translate(0, -pageTop);
        doc.drawContents(&painter, pageRect.translated(0, pageTop));
        painter.restore();
        pageTop += pageSize.height();
    }
    painter.end();
    Q_EMIT exportDone(mInfo.filename);
    deleteLater();
}

#include "moc_kaichatexportchataspdfjob.cpp"
