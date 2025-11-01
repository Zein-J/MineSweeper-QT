/*
 * Author: Zein Al Jaradat
 * Date: Feb 13, 2025
 *
 * gametile.h
 *
 * Image Resources by: Goose Ninja
 * Link: https://gooseninja.itch.io/pixel-minesweeper
 */
#ifndef GAMETILE_H
#define GAMETILE_H

#include <QAbstractButton>
#include <QMouseEvent>
#include <QPainter>
#include <QPaintEvent>

class GameTile : public QAbstractButton {
    Q_OBJECT

public:
    explicit GameTile(QWidget *parent = nullptr, int x = 0, int y = 0);

    void setFlag(bool val);
    bool isFlag();

    void setQuestion(bool bal);
    bool isQuestion();

    void setBomb(bool val);
    bool isBomb();

    void setHidden(bool val);
    bool isHidden();

    void revealTile();
    void setNumber(int num);
    int getNumber();

    int * getCords();

    void setTileImage(QString n);

    void setPixmap(const QPixmap& pm);
    QSize sizeHint() const;

    void setSize(int n);
    int getSize();

    ~GameTile();

private slots:
    void mousePressEvent(QMouseEvent *e);

signals:
    void rightClicked();

protected:
    void paintEvent(QPaintEvent *e);

private:
    bool flag, question, bomb, hidden;
    int number, size;
    int cords[2];
    QPixmap m_pixmap;
};

#endif // GAMETILE_H
