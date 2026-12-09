#pragma once

#include <QComboBox>

class QFrame;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;

namespace ac {
class SourcePicker final : public QComboBox {
public:
    explicit SourcePicker(QWidget *parent = nullptr);
    void showPopup() override;
    void hidePopup() override;

protected:
    bool eventFilter(QObject *object, QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    void updateMatches();
    void commitMatch(QListWidgetItem *item);

    QFrame *popup_;
    QLineEdit *search_;
    QListWidget *matches_;
    QLabel *noMatches_;
};
}
