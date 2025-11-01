/*
 * Author: Zein Al Jaradat
 * Date: Feb 13, 2025
 *
 * mainwindow.cpp
 *
 * Image Resources by: Goose Ninja
 * Link: https://gooseninja.itch.io/pixel-minesweeper
 */
#include "mainwindow.h"

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    revealed = 0;           // Number of revealed tiles
    start = true;           // Starting boolean, so first tile is not instantly lost
    running = true;         // Becomes false once game ends with win or lose
    grid = new QGridLayout; // Creating the gridlayout the buttons will be placed on
    grid->setSpacing(0);    // No spacing between the buttons

    p = new PopWindow(nullptr, this);   // PopUp window when game ends
    p->resize(500, 200);

    initializeGrid();       // Function to initialize tile variables and add to grid
}

// Allows other classes access to the grid
QGridLayout * MainWindow::getGridLayout()
{
    return grid;
}

void MainWindow::initializeGame(int start_x, int start_y)
{
    srand(time(0));
    int bombCount = BOMBS;
    int rand_x, rand_y;

    while (bombCount > 0)
    {
        rand_x = rand() % WIDTH;   // random numbers from 0 to and including 29
        rand_y = rand() % HEIGHT;   // random numbers from 0 to and including 15

        // initialize bombs away from the first revealed tile and the 3x3 surrounding it
        if (((rand_x > start_x + 1 || rand_x < start_x - 1) ||
             (rand_y > start_y + 1 || rand_y < start_y - 1)) &&
            !(buttonList[rand_x][rand_y]->isBomb()))
        {
            buttonList[rand_x][rand_y]->setBomb(true);
            bombCount--;
        }
    }

    // Initialize numbers
    int count = 0;
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            if (!buttonList[x][y]->isBomb())
            {
                if (x != 0 && buttonList[x-1][y]->isBomb()) // left
                {
                    count++;
                }
                if (x != WIDTH-1 && buttonList[x+1][y]->isBomb()) // right
                {
                    count++;
                }
                if (y != 0 && buttonList[x][y-1]->isBomb()) // top
                {
                    count++;
                }
                if (y != HEIGHT-1 && buttonList[x][y+1]->isBomb()) // bottom
                {
                    count++;
                }
                if (x != 0 && y != 0 && buttonList[x-1][y-1]->isBomb()) // top left
                {
                    count++;
                }
                if (x != WIDTH-1 && y != 0 && buttonList[x+1][y-1]->isBomb()) // top right
                {
                    count++;
                }
                if (x != 0 && y != HEIGHT-1 && buttonList[x-1][y+1]->isBomb())  // bottom left
                {
                    count++;
                }
                if (x != WIDTH - 1 && y != HEIGHT-1 && buttonList[x+1][y+1]->isBomb())  // bottom right
                {
                    count++;
                }
                buttonList[x][y]->setNumber(count);
                count = 0;
            }
        }
    }
    // End of Function
}

void MainWindow::resetToEmpty()
{
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            buttonList[x][y]->setFlag(false);
            buttonList[x][y]->setQuestion(false);
            buttonList[x][y]->setBomb(false);
            buttonList[x][y]->setHidden(true);
            buttonList[x][y]->setNumber(0);
            buttonList[x][y]->setTileImage("00");
        }
    }
    start = true;
    running = true;
    revealed = 0;
}

void MainWindow::initializeGrid()
{
    QSizePolicy sp_retain;

    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            buttonList[x][y] = new GameTile(this, x, y);   // Create new button at location in the 2D list

            // retain size when hidden, not needed now since using images but keeping it anyway
            sp_retain = buttonList[x][y]->sizePolicy();
            sp_retain.retainSizeWhenHidden();
            buttonList[x][y]->setSizePolicy(sp_retain);

            grid->addWidget(buttonList[x][y], y, x, 1, 1);  // Add each button to the grid, +x right, +y down

            // Connect button signal to appropriate slot
            connect(buttonList[x][y], &GameTile::released, this, &MainWindow::onLeftClicked);
            connect(buttonList[x][y], &GameTile::rightClicked, this, &MainWindow::onRightClicked);
        }
    }
}

void MainWindow::reveal(GameTile *tile)
{
    int x_cord = tile->getCords()[0];
    int y_cord = tile->getCords()[1];

    if (start)
    {
        initializeGame(x_cord, y_cord); // place the bombs and the numbers
        start = false;
    }

    // Exit the method if tile is not hidden
    if (!tile->isHidden())
    {
        return;
    }

    // Exit the method if tile is a bomb, Lose condition
    if (tile->isBomb())
    {
        for (int x = 0; x < WIDTH; x++)
        {
            for (int y = 0; y < HEIGHT; y++)
            {
                if (buttonList[x][y]->isBomb())
                {
                    buttonList[x][y]->revealTile();
                }
            }
        }
        tile->setTileImage("06");
        running = false;

        p->setImage("06");
        p->setText("You Lost, Play Again?");
        p->show();

        return;
    }

    tile->revealTile();
    revealed++;

    // Exit the method if all tiles revealed, Win condition
    if (revealed == WIN)
    {
        running = false;

        p->setImage("02");
        p->setText("You WON!, Play Again?");
        p->show();
    }

    // Reveal surrounding tiles if selected tile is blank
    if (tile->getNumber() == 0)
    {
        if (x_cord != 0)
        {
            reveal(buttonList[x_cord-1][y_cord]);
        }
        if (x_cord != WIDTH-1)
        {
            reveal(buttonList[x_cord+1][y_cord]);
        }
        if (y_cord != 0)
        {
            reveal(buttonList[x_cord][y_cord-1]);
        }
        if (y_cord != HEIGHT-1)
        {
            reveal(buttonList[x_cord][y_cord+1]);
        }
        if (x_cord != 0 && y_cord != 0)
        {
            reveal(buttonList[x_cord-1][y_cord-1]);
        }
        if (x_cord != WIDTH-1 && y_cord != 0)
        {
            reveal(buttonList[x_cord+1][y_cord-1]);
        }
        if (x_cord != 0 && y_cord != HEIGHT-1)
        {
            reveal(buttonList[x_cord-1][y_cord+1]);
        }
        if (x_cord != WIDTH-1 && y_cord != HEIGHT-1)
        {
            reveal(buttonList[x_cord+1][y_cord+1]);
        }
    }
}

void MainWindow::onLeftClicked()
{
    if (!running)   // if game ended, stop game
    {
        return;
    }

    GameTile* pressedButton = qobject_cast<GameTile*>(sender());

    reveal(pressedButton);
}

void MainWindow::onRightClicked()
{
    if (!running)   // if game ended, stop game
    {
        return;
    }

    GameTile* pressedButton = qobject_cast<GameTile*>(sender());

    if (pressedButton->isQuestion())    // if question mark
    {
        pressedButton->setQuestion(false);  // set false and go back to default
    }
    else if (pressedButton->isFlag())   // if flag
    {
        pressedButton->setQuestion(true);   // set question mark
    }
    else    // if default set flag
    {
        pressedButton->setFlag(true); // Set flag on unexplored tile
    }
}

MainWindow::~MainWindow()   // Deconstructor
{
    /*
     * Qt deconstructs the program
    for (int x = 0; x < WIDTH; x++)
    {
        for (int y = 0; y < HEIGHT; y++)
        {
            grid->removeWidget(grid->itemAtPosition(y, x)->widget());
            delete buttonList[x][y];
        }
    }
    delete **buttonList;
    delete grid;
    delete p;
    */
}
