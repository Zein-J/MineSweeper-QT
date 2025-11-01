/*
 * Author: Zein Al Jaradat
 * Date: Feb 13, 2025
 *
 * main.cpp
 *
 * Image Resources by: Goose Ninja
 * Link: https://gooseninja.itch.io/pixel-minesweeper
 */
#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w(nullptr);

    QGridLayout* grid = w.getGridLayout();
    QWidget* mainWidget = new QWidget();
    mainWidget->setLayout(grid);

    w.setCentralWidget(mainWidget);
    w.show();

    return a.exec();
}
