/*
 * Author: Zein Al Jaradat
 * Date: Feb 13, 2025
 *
 * popwindow.cpp
 *
 * Image Resources by: Goose Ninja
 * Link: https://gooseninja.itch.io/pixel-minesweeper
 */
#include "popwindow.h"

#include <mainwindow.h>

using namespace std;

PopWindow::PopWindow(QWidget *parent, void *m)
    : QWidget(parent)
{
    game = (MainWindow*)m;   // Passing mainwindow object in order to reset game state

    // Void pointer because I can't include <mainwindow.h> in <popwindow.h>
    // It would loop include becausee <popwindow.h> is already in <mainwindow.h>

    // Create objects, make "this" the parent
    image =  new QLabel(this);
    message = new QLabel("Cheese Burger", this);
    playAgain = new QPushButton("Try Again?", this);
    quit = new QPushButton("Quit", this);

    textFont.setPointSize(20);  // Text font to customize text on the labels

    message->setFont(textFont); // Setting this font on the objects
    playAgain->setFont(textFont);
    quit->setFont(textFont);

    image->setAlignment(Qt::AlignCenter);   // Align center
    message->setAlignment(Qt::AlignCenter);

    this->setImage("02");   // setting default Image

    message->setMinimumSize(QSize(100, 50));    // Set Sizes
    playAgain->setMinimumSize(QSize(100, 50));
    quit->setMinimumSize(QSize(100, 50));

    gridLayout = new QGridLayout;   // Grid Layout for all the widgets

    gridLayout->addWidget(image, 0, 0, 1, 1);   // Adding objects to layout
    gridLayout->addWidget(message, 0, 1, 1, 2);
    gridLayout->addWidget(playAgain, 1, 1, 1, 1);
    gridLayout->addWidget(quit, 1, 2, 1, 1);

    this->setLayout(gridLayout);    // Setting layout on popwinddow

    // Connecting buttons to functions
    connect(playAgain, &QPushButton::released, this, &PopWindow::handlePlayButton);
    connect(quit, &QPushButton::released, this, &PopWindow::handleQuitButton);
}

// Allows other classes to change the text
void PopWindow::setText(QString m)
{
    message->setText(m);
}

// Allows other classes to change the image
// Usage "object.setImage(n);" with n being 00 up to 15 (01, 02, 03, ...)
void PopWindow::setImage(QString n)
{
    QString path = ":/resources/minesweeper_";
    path.append(n);
    path.append(".png");

    // pixmap of the image at the file location
    QPixmap imageToDisplay(path);

    // set pixmap scaled up and without blurry pixels to image qlabel
    image->setPixmap(imageToDisplay.scaled(128, 128, Qt::IgnoreAspectRatio, Qt::FastTransformation));
}

void PopWindow::handlePlayButton()
{
    MainWindow* pointer = (MainWindow*) game;

    pointer->resetToEmpty();

    this->close();
}

void PopWindow::handleQuitButton()
{
    /*
     * Qt deconstructs the program
    MainWindow* pointer = (MainWindow*) game;
    pointer->MainWindow::~MainWindow();
    PopWindow::~PopWindow();
    */

    QApplication::quit();   // Quit application
}

PopWindow::~PopWindow()
{
    /*
     * Qt deconstructs the program
    delete (MainWindow*)game; not needed
    delete gridLayout;
    delete image;
    delete message;
    delete playAgain;
    delete quit;
    */
}
