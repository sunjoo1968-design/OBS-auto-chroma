#include "source-picker.hpp"

#include <QFrame>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QScreen>
#include <QSignalBlocker>
#include <QVBoxLayout>
#include <algorithm>

namespace ac {
SourcePicker::SourcePicker(QWidget *parent)
    : QComboBox(parent), popup_(new QFrame(this, Qt::Popup)),
      search_(new QLineEdit(popup_)), matches_(new QListWidget(popup_)),
      noMatches_(new QLabel(QStringLiteral("검색 결과 없음"), popup_))
{
    popup_->setFrameShape(QFrame::StyledPanel);
    auto *layout = new QVBoxLayout(popup_);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(4);
    search_->setPlaceholderText(QStringLiteral("소스 이름 검색"));
    search_->setAccessibleName(search_->placeholderText());
    search_->setClearButtonEnabled(true);
    search_->installEventFilter(this);
    matches_->setFocusPolicy(Qt::NoFocus);
    matches_->setUniformItemSizes(true);
    matches_->setTextElideMode(Qt::ElideRight);
    matches_->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    noMatches_->setAlignment(Qt::AlignCenter);
    layout->addWidget(search_);
    layout->addWidget(matches_, 1);
    layout->addWidget(noMatches_, 1);

    connect(search_, &QLineEdit::textChanged, this, &SourcePicker::updateMatches);
    connect(search_, &QLineEdit::returnPressed, this, [this] { commitMatch(matches_->currentItem()); });
    connect(matches_, &QListWidget::itemClicked, this, &SourcePicker::commitMatch);
}

void SourcePicker::showPopup()
{
    if (!isEnabled() || popup_->isVisible()) return;
    {
        const QSignalBlocker block(search_);
        search_->clear();
    }
    updateMatches();
    for (int row = 0; row < matches_->count(); ++row) {
        if (matches_->item(row)->data(Qt::UserRole).toInt() == currentIndex()) {
            matches_->setCurrentRow(row);
            matches_->scrollToItem(matches_->currentItem());
            break;
        }
    }

    const QPoint below = mapToGlobal(QPoint(0, height()));
    const QPoint above = mapToGlobal(QPoint());
    const QRect area = screen()->availableGeometry();
    const int rowHeight = matches_->count() ? matches_->sizeHintForRow(0) : fontMetrics().height();
    const int desiredHeight = search_->sizeHint().height() + 22 +
        std::clamp(matches_->count(), 3, 9) * std::max(rowHeight, 20);
    const int roomBelow = area.bottom() + 1 - below.y();
    const int roomAbove = above.y() - area.top();
    const bool openBelow = roomBelow >= desiredHeight || roomBelow >= roomAbove;
    const int popupHeight = std::min(desiredHeight, area.height());
    const int popupWidth = std::min(std::max(width(), 220), area.width());
    const int x = std::clamp(below.x(), area.left(), area.right() + 1 - popupWidth);
    const int y = std::clamp(openBelow ? below.y() : above.y() - popupHeight,
                             area.top(), area.bottom() + 1 - popupHeight);
    popup_->setGeometry(x, y, popupWidth, popupHeight);
    popup_->show();
    search_->setFocus(Qt::PopupFocusReason);
}

void SourcePicker::hidePopup()
{
    popup_->hide();
    QComboBox::hidePopup();
}

void SourcePicker::updateMatches()
{
    const QString query = search_->text().trimmed();
    matches_->clear();
    for (int index = 0; index < count(); ++index) {
        const QString name = itemText(index);
        if (!query.isEmpty() &&
            (itemData(index).toString().isEmpty() || !name.contains(query, Qt::CaseInsensitive))) continue;
        auto *item = new QListWidgetItem(name, matches_);
        item->setData(Qt::UserRole, index);
        item->setToolTip(name);
    }
    const bool hasMatches = matches_->count() > 0;
    matches_->setVisible(hasMatches);
    noMatches_->setVisible(!hasMatches);
    if (hasMatches) matches_->setCurrentRow(0);
}

void SourcePicker::commitMatch(QListWidgetItem *item)
{
    if (!item || !popup_->isVisible() || !isEnabled()) return;
    const int index = item->data(Qt::UserRole).toInt();
    hidePopup();
    setFocus(Qt::PopupFocusReason);
    setCurrentIndex(index);
}

bool SourcePicker::eventFilter(QObject *object, QEvent *event)
{
    if (object == search_ && event->type() == QEvent::KeyPress) {
        const int key = static_cast<QKeyEvent *>(event)->key();
        if (key == Qt::Key_Escape) {
            hidePopup();
            setFocus(Qt::PopupFocusReason);
            return true;
        }
        if (key == Qt::Key_Up || key == Qt::Key_Down) {
            if (matches_->count()) {
                const int offset = key == Qt::Key_Up ? -1 : 1;
                matches_->setCurrentRow(std::clamp(matches_->currentRow() + offset, 0, matches_->count() - 1));
                matches_->scrollToItem(matches_->currentItem());
            }
            return true;
        }
    }
    return QComboBox::eventFilter(object, event);
}

void SourcePicker::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Space:
    case Qt::Key_Return:
    case Qt::Key_Enter:
    case Qt::Key_Up:
    case Qt::Key_Down:
    case Qt::Key_F4:
        showPopup();
        event->accept();
        return;
    default:
        event->ignore();
    }
}

void SourcePicker::wheelEvent(QWheelEvent *event)
{
    event->ignore();
}
}
