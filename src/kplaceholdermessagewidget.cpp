// SPDX-FileCopyrightText: 2025 g10 Code GmbH
// SPDX-FileContributor: Tobias Fella <tobias.fella@gnupg.com>
// SPDX-FileContributor: Carl Schwan <carl.schwan@gnupg.com>
// SPDX-FileContributor: Kai Uwe Broulik <kde@broulik.de>
// SPDX-License-Identifier: LGPL-2.0-or-later

#include "kplaceholdermessagewidget.h"

#include <KTitleWidget>
#include <QAbstractItemView>
#include <QActionEvent>
#include <QEvent>
#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>

class KPlaceholderMessageWidgetPrivate
{
public:
    KPlaceholderMessageWidgetPrivate(KPlaceholderMessageWidget *qq)
        : q(qq)
    {
    }
    KPlaceholderMessageWidget *const q;
    QLabel *icon;
    KTitleWidget *title;
    QLabel *label;
    QVBoxLayout *actionsLayout;
    QToolButton *actionButton = nullptr;
    QAbstractItemView *parentView = nullptr;

    void maybeMonitorView();
    void adjustPosition();
};

KPlaceholderMessageWidget::KPlaceholderMessageWidget(QWidget *parent)
    : QWidget(parent)
    , d(std::make_unique<KPlaceholderMessageWidgetPrivate>(this))
{
    auto *layout = new QVBoxLayout(this);
    layout->addStretch();
    // TODO KIconWidget.
    d->icon = new QLabel(this);
    d->icon->setAlignment(Qt::AlignHCenter);
    d->icon->setVisible(false);
    layout->addWidget(d->icon);
    d->title = new KTitleWidget(this);
    d->title->setTextFormat(Qt::PlainText);

    layout->addWidget(d->title, 0, Qt::AlignHCenter);
    d->label = new QLabel(this);
    d->label->setAlignment(Qt::AlignHCenter);
    d->label->setWordWrap(true);
    d->label->setOpenExternalLinks(true);
    d->label->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::LinksAccessibleByMouse);
    d->label->setTextFormat(Qt::PlainText);
    layout->addWidget(d->label);

    d->actionsLayout = new QVBoxLayout();
    d->actionsLayout->addStretch();
    layout->addLayout(d->actionsLayout);

    d->maybeMonitorView();
    d->adjustPosition();
}

KPlaceholderMessageWidget::~KPlaceholderMessageWidget() = default;

void KPlaceholderMessageWidgetPrivate::maybeMonitorView()
{
    if (parentView) {
        parentView->removeEventFilter(q);
    }
    parentView = qobject_cast<QAbstractItemView *>(q->parent());
    if (parentView) {
        parentView->installEventFilter(q);
        adjustPosition();
    }
}

void KPlaceholderMessageWidgetPrivate::adjustPosition()
{
    if (parentView) {
        q->setMaximumWidth(parentView->width() - /* gridUnit */ 18 * 4);
        q->move((parentView->width() - q->width()) / 2, (parentView->height() - q->height()) / 2);
    }
}

bool KPlaceholderMessageWidget::event(QEvent *event)
{
    switch (event->type()) {
    case QEvent::ParentChange:
        d->maybeMonitorView();
        break;

    case QEvent::ActionAdded: {
        auto *e = static_cast<QActionEvent *>(event);
        if (!d->actionButton) {
            // Using QToolButton (making it look like a QPushButton) so we can just use setDefaultAction.
            d->actionButton = new QToolButton(this);
            d->actionButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
            d->actionButton->setAutoRaise(false);
            d->actionButton->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Minimum);
            d->actionsLayout->addWidget(d->actionButton, 0, Qt::AlignHCenter);
        }
        d->actionButton->setDefaultAction(e->action());
        d->actionButton->show();
        break;
    }
    case QEvent::ActionRemoved: {
        auto *e = static_cast<QActionEvent *>(event);
        // When the action is deleted, the toolbutton's defaultAction will be null by the time we get here,
        // so handle both the action matching or the button not having any action (anymore).
        if (d->actionButton && (!d->actionButton->defaultAction() || d->actionButton->defaultAction() == e->action())) {
            d->actionButton->hide();
        }
        break;
    }

    default:
        break;
    }

    return QWidget::event(event);
}

bool KPlaceholderMessageWidget::eventFilter(QObject *object, QEvent *event)
{
    if (d->parentView && object == d->parentView) {
        switch (event->type()) {
        case QEvent::Resize:
        case QEvent::LayoutRequest:
            d->adjustPosition();
            break;
        default:
            break;
        }
    }

    return QObject::eventFilter(object, event);
}

void KPlaceholderMessageWidget::setTitle(const QString &title)
{
    d->title->setText(title);
}

QString KPlaceholderMessageWidget::title() const
{
    return d->title->text();
}

void KPlaceholderMessageWidget::setText(const QString &text)
{
    d->label->setText(text);
}

QString KPlaceholderMessageWidget::text() const
{
    return d->label->text();
}

void KPlaceholderMessageWidget::setTextFormat(Qt::TextFormat format)
{
    d->label->setTextFormat(format);
}

Qt::TextFormat KPlaceholderMessageWidget::textFormat() const
{
    return d->label->textFormat();
}

void KPlaceholderMessageWidget::setIcon(const QIcon &icon)
{
    const QPixmap pixmap = icon.pixmap(128, 128);
    d->icon->setPixmap(pixmap);
    d->icon->setVisible(!pixmap.isNull());
}

void KPlaceholderMessageWidget::setPixmap(const QPixmap &pixmap)
{
    d->icon->setPixmap(pixmap);
    d->icon->setVisible(!pixmap.isNull());
}
