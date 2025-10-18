#include <iostream>
#include <windows.h>
#include <conio.h>
#include <string>
#include <vector>
#include <deque>

using namespace std;

struct Point {
    int y, x;
};

deque <Point> snake;
const int HEIGTH = 21, WIDTH = 40;
int apple_y = 10, apple_x = 30;
int temp_tail_x = -1, temp_tail_y = -1;
int dx = 1, dy = 0;
int snake_size = 1;
char Field[HEIGTH][WIDTH]; 

void moveCursor(int x, int y) {
    if (x == -1 && y == -1) return;
    COORD coord = { x, y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    cout << Field[y][x];
}

void drawBorder() {
    for (int i = 0; i < HEIGTH; ++i) {
        Field[i][0] = '#';
        Field[i][WIDTH - 1] = '#';
    }
    for (int i = 0; i < WIDTH; ++i) {
        Field[0][i] = '#';
        Field[HEIGTH - 1][i] = '#';
    }
    for (int i = 1; i < HEIGTH - 1; ++i) {
        for (int j = 1; j < WIDTH - 1; ++j) {
            Field[i][j] = ' ';
        }
    }
    Field[snake.back().y][snake.back().x] = 'O';
    Field[apple_y][apple_x] = 'A';
    for (int i = 0; i < HEIGTH; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            cout << Field[i][j];
        }
        cout << "\n";
    }
}

void Button() {
    if (_kbhit()) {
        char button = _getch();
        if (button == 'a') dx = -1, dy = 0;
        if (button == 'w') dx = 0, dy = -1;
        if (button == 's') dx = 0, dy = 1;
        if (button == 'd') dx = 1, dy = 0;
        Field[snake.front().y][snake.front().x] = ' ';
        temp_tail_x = snake.front().x;
        temp_tail_y = snake.front().y;
        for (int i = 0; i < snake.size(); ++i) {
            if (i != snake.size() - 1) {
                snake[i].x += snake[i + 1].x - snake[i].x;
                snake[i].y += snake[i + 1].y - snake[i].y;
            }
            else {
                snake[i].x += dx;
                snake[i].y += dy;
            }
            Field[snake[i].y][snake[i].x] = 'O';
        }
        if (snake.back().x == apple_x && snake.back().y == apple_y) {
            snake.push_front({snake.front().y - dy, snake.front().x - dx});
            while (Field[apple_y][apple_x] != ' ') {
                apple_x = rand() % 38 + 1;
                apple_y = rand() % 19 + 1;
            }
            Field[apple_y][apple_x] = 'A';
            return;
        }
    }
    else {
        Field[snake.front().y][snake.front().x] = ' ';
        temp_tail_x = snake.front().x;
        temp_tail_y = snake.front().y;
        for (int i = 0; i < snake.size(); ++i) {
            if (i != snake.size() - 1) {
                snake[i].x += snake[i + 1].x - snake[i].x;
                snake[i].y += snake[i + 1].y - snake[i].y;
            }
            else {
                snake[i].x += dx;
                snake[i].y += dy;
            }
            Field[snake[i].y][snake[i].x] = 'O';
        }
        if (snake.back().x == apple_x && snake.back().y == apple_y) {
            snake.push_front({ snake.front().y - dy, snake.front().x - dx });
            while (Field[apple_y][apple_x] != ' ') {
                apple_x = rand() % 38 + 1;
                apple_y = rand() % 19 + 1;
            }
            Field[apple_y][apple_x] = 'A';
            return;
        }
    }
}

void hideCursor() {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(out, &cursorInfo);
}

bool GameOver() {
    if (snake.back().x == 0 || snake.back().x == WIDTH - 1 || snake.back().y == 0 || snake.back().y == HEIGTH - 1) {
        return false;
    }
    for (int i = 0; i < snake.size() - 1; ++i) {
        if (snake.back().x == snake[i].x && snake.back().y == snake[i].y) return false;
    }
    return true;
}

int main() {
    snake.push_back({10, 8});
    srand(time(0));
    drawBorder();
    while (GameOver()) {
        //hideCursor();
        Button();
        for (auto s : snake) {
            moveCursor(s.x, s.y);
        }
        moveCursor(temp_tail_x, temp_tail_y);
        moveCursor(apple_x, apple_y);
        Sleep(200);
    }
    moveCursor(0, 25);
    cout << "GAME IS OVER!\n"; // Окончание игры
    return 0;
}
