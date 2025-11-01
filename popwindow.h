/*
 * Author: Zein Al Jaradat
 * Date: Feb 13, 2025
 *
 * popwindow.h
 *
 * Image Resources by: Goose Ninja
 * Link: https://gooseninja.itch.io/pixel-minesweeper
 */
#ifndef POPWINDOW_H
#define POPWINDOW_H

#include <QApplication>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QPixmap>

namespace Ui {
class PopWindow;
}

class PopWindow : public QWidget
{
    Q_OBJECT

public:
    PopWindow(QWidget *parent = nullptr, void *m = nullptr);

    void setText(QString m);
    void setImage(QString n);

    ~PopWindow();

private slots:
    void handlePlayButton();
    void handleQuitButton();

private:
    void *game;
    QGridLayout *gridLayout;
    QLabel *image;
    QLabel *message;
    QPushButton *playAgain;
    QPushButton *quit;
    QFont textFont;
};
#endif // POPWINDOW_H
