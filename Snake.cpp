#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>

using namespace std;

int width, height; // Grid dimensions will be defined by the user
bool gameover = false;

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };
Direction dir;

struct SnakeSegment {
    int x, y;
};

struct Snake {
    vector<SnakeSegment> body;
    int length;
} snake;

struct Fruit {
    int x, y;
} fruit;

vector<pair<int, int>> obstacles;
Fruit bonusFruit; // The bonus fruit

int playTime = 0; // Time counter for the game

void generateObstacles() {
    obstacles.clear();
    int totalCells = width * height;
    int obstacleCount = totalCells / 20; // 5% obstacles

    while (obstacles.size() < obstacleCount) {
        int ox = rand() % width;
        int oy = rand() % height;

        // Don't place on fruit or snake
        if ((ox == fruit.x && oy == fruit.y) || 
            (ox == snake.body[0].x && oy == snake.body[0].y))
            continue;

        bool overlap = false;
        for (auto& seg : snake.body) {
            if (seg.x == ox && seg.y == oy) {
                overlap = true;
                break;
            }
        }
        if (!overlap) obstacles.push_back({ ox, oy });
    }
}

void generateBonusFruit() {
    bonusFruit.x = rand() % width;
    bonusFruit.y = rand() % height;
}

void welcome() {
    system("cls");
    cout << "===============================" << endl;
    cout << "      SNAKE GAME - C++         " << endl;
    cout << "===============================" << endl;

    // Prompt for grid size with validation
    do {
        cout << "Enter grid width (greater than 1): ";
        cin >> width;
    } while (width <= 1);  // Ensure grid width is positive

    do {
        cout << "Enter grid height (greater than 1): ";
        cin >> height;
    } while (height <= 1);  // Ensure grid height is positive

    cout << "Controls: W A S D to move" << endl;
    cout << "Avoid walls, yourself, and obstacles!" << endl;
    cout << "Press any key to start..." << endl;
    _getch();
}

void setup() {
    snake.body.clear();
    SnakeSegment head = { width / 2, height / 2 };
    snake.body.push_back(head);
    snake.length = 1;
    dir = STOP;

    fruit.x = rand() % width;
    fruit.y = rand() % height;

    generateObstacles(); // Generate 5% obstacles
    generateBonusFruit();   // Generate bonus fruit

    playTime = 0; // Reset the playtime clock
}

void render() {
    // Draw border
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (x == 0) cout << "#";

            bool printed = false;

            // Draw snake head
            if (snake.body[0].x == x && snake.body[0].y == y) {
                cout << "O"; printed = true;
            }
            else {
                // Draw snake body
                for (int i = 1; i < snake.body.size(); i++) {
                    if (snake.body[i].x == x && snake.body[i].y == y) {
                        cout << "@"; printed = true; break;
                    }
                }

                // Draw fruit (dot)
                if (!printed && fruit.x == x && fruit.y == y) {
                    cout << "F"; printed = true;
                }

                // Draw bonus fruit (*)
                if (!printed && bonusFruit.x == x && bonusFruit.y == y) {
                    cout << "#"; printed = true;
                }

                // Draw obstacles
                if (!printed) {
                    for (auto& obs : obstacles) {
                        if (obs.first == x && obs.second == y) {
                            cout << "* "; printed = true; break;
                        }
                    }
                }

                // Draw empty space
                if (!printed) cout << " ";
            }

            if (x == width - 1) cout << "#";
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    // Display playtime
    cout << "Playtime: " << playTime / 10 << " seconds" << endl;
}

void command() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'w': dir = UP; break;
        case 's': dir = DOWN; break;
        case 'a': dir = LEFT; break;
        case 'd': dir = RIGHT; break;
        }
    }
}

void save() {
    SnakeSegment prev = snake.body[0];
    SnakeSegment temp;

    switch (dir) {
    case LEFT: snake.body[0].x--; break;
    case RIGHT: snake.body[0].x++; break;
    case UP: snake.body[0].y--; break;
    case DOWN: snake.body[0].y++; break;
    default: break;
    }

    for (int i = 1; i < snake.length; i++) {
        temp = snake.body[i];
        snake.body[i] = prev;
        prev = temp;
    }
}

void display() {
    // Check collision with wall
    if (snake.body[0].x < 0 || snake.body[0].x >= width || snake.body[0].y < 0 || snake.body[0].y >= height)
        gameover = true;

    // Check collision with tail
    for (int i = 1; i < snake.length; i++)
        if (snake.body[i].x == snake.body[0].x && snake.body[i].y == snake.body[0].y)
            gameover = true;

    // Check collision with obstacles
    for (auto& obs : obstacles)
        if (obs.first == snake.body[0].x && obs.second == snake.body[0].y)
            gameover = true;

    // Check collision with fruit
    if (snake.body[0].x == fruit.x && snake.body[0].y == fruit.y) {
        snake.length++;
        snake.body.push_back({ -1, -1 }); // Placeholder for new segment
        fruit.x = rand() % width;
        fruit.y = rand() % height;

        // Every 5 points, generate bonus food
        if (snake.length % 5 == 0) {
            generateBonusFruit();
        }
    }

    // Check collision with bonus fruit
    if (snake.body[0].x == bonusFruit.x && snake.body[0].y == bonusFruit.y) {
        snake.length += 2; // Bonus food gives extra length
        snake.body.push_back({ -1, -1 }); // Placeholder for new segment
        generateBonusFruit(); // Generate new bonus food
    }
}

bool playAgainPrompt() {
    cout << "\nPress R to restart or any other key to exit..." << endl;
    char ch = _getch();
    return ch == 'r' || ch == 'R';
}

int main() {
    srand(time(0)); // Seed random number generator

    HANDLE wndHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    welcome();

    while (true) {
        gameover = false;
        setup();

        while (!gameover) {
            SetConsoleCursorPosition(wndHandle, { 0, 0 });
            render();
            command();
            save();
            display();
            cout << "SCORE: " << (snake.length - 1) << endl;
            playTime++;  // Increment playtime clock every loop
            Sleep(400);  // Speed of game
        }

        if (snake.length == width * height) {
            cout << "Congratulations.. You win!!!" << endl;
            system("color 0A");
        } else {
            cout << "Game over.. Nice try!" << endl;
            system("color 0C");
        }

        if (!playAgainPrompt()) break;
    }

    return 0;
}
