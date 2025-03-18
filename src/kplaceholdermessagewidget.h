// SPDX-FileCopyrightText: 2025 g10 Code GmbH
// SPDX-FileContributor: Tobias Fella <tobias.fella@gnupg.com>
// SPDX-FileContributor: Carl Schwan <carl.schwan@gnupg.com>
// SPDX-License-Identifier: LGPL-2.0-or-later

#pragma once

#include <kwidgetsaddons_export.h>

#include <QWidget>

#include <memory>

class QAction;
class QEvent;
class QObject;

/*!
 * \class KPlaceholderMessageWidget
 * \inmodule KWidgetsAddons
 *
 * \brief A placeholder widget to show when a view or area is empty.
 *
 * KPlaceholderMessageWidget shows an icon, a title, an optional explanation text,
 * and an optional action button. It is useful for empty states, for example when
 * a list has no items or when loading content failed.
 *
 * When the parent widget is a QAbstractItemView, the placeholder automatically
 * centers itself over the view and updates its position when the view is resized.
 *
 * Example: showing a placeholder when a view has no content
 * \code
 * auto *view = new QListView(parent);
 * view->setModel(model);
 *
 * auto *placeholder = new KPlaceholderMessageWidget(view);
 * placeholder->setIcon(QIcon::fromTheme(QStringLiteral("edit-none")));
 * placeholder->setTitle(i18nc("@title", "No Items"));
 * placeholder->setText(i18nc("@info", "There are no items to show."));
 *
 * auto *createAction = new QAction(QIcon::fromTheme(QStringLiteral("list-add")), i18nc("@action:button", "Add Item"), placeholder);
 * placeholder->addAction(createAction);
 *
 * const auto updatePlaceholder = [view, model, placeholder]() {
 *     placeholder->setVisible(model->rowCount() == 0);
 * };
 * connect(model, &QAbstractItemModel::rowsInserted, view, updatePlaceholder);
 * connect(model, &QAbstractItemModel::rowsRemoved, view, updatePlaceholder);
 * connect(model, &QAbstractItemModel::modelReset, view, updatePlaceholder);
 * updatePlaceholder();
 * \endcode
 *
 * \sa QWidget::addAction
 *
 * \since 6.34
 */
class KWIDGETSADDONS_EXPORT KPlaceholderMessageWidget : public QWidget
{
    Q_OBJECT

public:
    /*!
     * Constructs a placeholder message widget.
     *
     * When the parent widget is a QAbstractItemView, the placeholder automatically
     * centers itself over the view and updates its position when the view is resized.
     *
     * \a parent the parent widget
     */
    explicit KPlaceholderMessageWidget(QWidget *parent = nullptr);

    /*!
     * Destroys the placeholder message widget.
     */
    ~KPlaceholderMessageWidget() override;

    /*!
     * Returns the title shown by the placeholder.
     */
    [[nodiscard]] QString title() const;

    /*!
     * Sets the title shown by the placeholder.
     *
     * \a title the title text
     */
    void setTitle(const QString &title);

    /*!
     * Returns the explanatory text shown by the placeholder.
     */
    [[nodiscard]] QString text() const;

    /*!
     * Sets the explanatory text shown by the placeholder.
     *
     * \a text the explanatory text
     */
    void setText(const QString &text);

    /*!
     * Returns the text format used for the explanatory text.
     */
    [[nodiscard]] Qt::TextFormat textFormat() const;

    /*!
     * Sets the text format used for the explanatory text.
     *
     * The default is Qt::PlainText.
     *
     * \a format the text format
     */
    void setTextFormat(Qt::TextFormat format);

    /*!
     * Sets the icon shown by the placeholder.
     *
     * \a icon the icon to display
     *
     * \sa setPixmap()
     */
    void setIcon(const QIcon &icon);

    /*!
     * Sets the pixmap shown by the placeholder.
     *
     * \a pixmap the pixmap to display
     *
     * \sa setIcon()
     */
    void setPixmap(const QPixmap &pixmap);

protected:
    bool event(QEvent *event) override;
    bool eventFilter(QObject *object, QEvent *event) override;

private:
    std::unique_ptr<class KPlaceholderMessageWidgetPrivate> d;
};
