/*
 * Author: Zein Al Jaradat
 * Date: Feb 13, 2025
 *
 * gametile.cpp
 *
 * Image Resources by: Goose Ninja
 * Link: https://gooseninja.itch.io/pixel-minesweeper
 */
#include "gametile.h"

GameTile::GameTile(QWidget *parent, int x, int y)
    : QAbstractButton(parent)
{
    // default values, if x and y not in parameters then default x = 0, y = 0
    flag = false;
    question = false;
    bomb = false;
    hidden = true;
    number = 0;
    cords[0] = x;
    cords[1] = y;
    size = 45;
    this->setTileImage("00");   // Set pixmap for that tile, with 00 being unexlored tile
}

void GameTile::setFlag(bool val)
{
    if (val && this->isHidden())
    {
        flag = val;
        this->setTileImage("02"); // Set to unexplored flag
    }
    else
    {
        flag = false;
    }
}

bool GameTile::isFlag()
{
    return flag;
}

void GameTile::setQuestion(bool val)
{
    if (this->isFlag() && val && this->isHidden())
    {
        flag = false;
        question = val;
        this->setTileImage("03");
    }
    else if (!val && this->isHidden())
    {
        question = val;
        this->setTileImage("00");
    }
}

bool GameTile::isQuestion()
{
    return question;
}

void GameTile::setBomb(bool val)
{
    bomb = val;
    // this->setTileImage("05");    // For testing the game quicker
}

bool GameTile::isBomb()
{
    return bomb;
}

void GameTile::setHidden(bool val)
{
    hidden = val;

    if (!hidden)
    {
        flag = false;
        question = false;
    }
}

bool GameTile::isHidden()
{
    return hidden;
}

void GameTile::revealTile()
{
    int num = number;

    // Set numbers and blank spaces to respective image once revealed
    if (number == 0 && !this->isBomb())
    {
        this->setTileImage("01");
    }
    else if (number > 0)
    {
        // making sure to get the correct file path
        QString spriteVal = "";
        num += 7;

        if (number == 1)
        {
            spriteVal.append("08");
        }
        else if (number == 2)
        {
            spriteVal.append("09");
        }
        else
        {
            QString s = QString::number(num);
            spriteVal.append(s);
        }

        this->setTileImage(spriteVal);
    }
    else if (this->isBomb())
    {
        this->setTileImage("05");
    }
    setHidden(false);
}

void GameTile::setNumber(int num)
{
    number = num;
}

int GameTile::getNumber()
{
    return number;
}

int * GameTile::getCords()
{
    return cords;
}

// Allows other classes to change the tile image
// Usage "object.setTileImage(tile, n);" with n being 00 up to 15 (01, 02, 03, ...)
void GameTile::setTileImage(QString n)
{
    QString path = ":/resources/minesweeper_";  // File path to tile images
    path.append(n);
    path.append(".png");

    // pixmap of the image at the file location
    QPixmap imageToDisplay(path);

    // set pixmap to scale and without blurry pixels to tile
    this->setPixmap(imageToDisplay.scaled(size, size, Qt::IgnoreAspectRatio, Qt::FastTransformation));
}

void GameTile::setPixmap(const QPixmap& pm)
{
    m_pixmap = pm;
    update();
}

QSize GameTile::sizeHint() const
{
    return m_pixmap.size();
}

void GameTile::setSize(int n)
{
    size = n;
    this->setPixmap(m_pixmap.scaled(size, size, Qt::IgnoreAspectRatio, Qt::FastTransformation));
}

int GameTile::getSize()
{
    return size;
}

// Right click mouse event
void GameTile::mousePressEvent(QMouseEvent *e)
{
    if (e->button()==Qt::RightButton)
    {
        emit rightClicked();
    }
    else
    {
        QAbstractButton::mousePressEvent(e);    // default pressed event, so left click also works
    }
}

void GameTile::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.drawPixmap(0, 0, m_pixmap);
}

GameTile::~GameTile() {}
