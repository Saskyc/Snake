#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>

void delay(float miliseconds)
{
    // Storing start time
    clock_t start_time = clock();

    // looping till required time is not achieved
    while (clock() < start_time + miliseconds);
}

enum Direction {
    Up,
    Left,
    Down,
    Right,
    None,
};

enum Direction GetDirection() {
    if (!_kbhit()) {
        return None;
    }
    int a = getch();
    //printf("%d", a);
    //printf("\n");

    char ch = a;
    if (ch == 'w' || ch == 'W' || a == 72) {
        return Up;
    }
    if (ch == 'a' || ch == 'A' || a == 75) {
        return Left;
    }
    if (ch == 's' || ch == 'S' || a == 80) {
        return Down;
    }
    if (ch == 'd' || ch == 'D' || a == 77) {
        return Right;
    }
    return None;
}

typedef struct {
    int x;
    int y;
} SnakeBlock;

static char AA = 'X'; //Y:1 X:1
static char AB = 'X'; //Y:1 X:2
static char AC = 'X'; //Y:1 X:3
static char AD = 'X'; //Y:1 X:4

static char BA = 'X'; //Y:2 X:1
static char BB = 'D'; //Y:2 X:2
static char BC = 'X'; //Y:2 X:3
static char BD = 'X'; //Y:2 X:4

static char CA = 'X'; //Y:3 X:1
static char CB = 'X'; //Y:3 X:2
static char CC = 'X'; //Y:3 X:3
static char CD = 'X'; //Y:3 X:4

static char DA = 'X'; //Y:4 X:1
static char DB = 'X'; //Y:4 X:2
static char DC = 'X'; //Y:4 X:3
static char DD = 'X'; //Y:4 X:4

void clear() {
    printf("\033[2J\033[H");
}

void draw() {
    printf("%c", AA);
    printf("%c", AB);
    printf("%c", AC);
    printf("%c", AD);
    printf("%c", '\n');

    printf("%c", BA);
    printf("%c", BB);
    printf("%c", BC);
    printf("%c", BD);
    printf("%c", '\n');

    printf("%c", CA);
    printf("%c", CB);
    printf("%c", CC);
    printf("%c", CD);
    printf("%c", '\n');

    printf("%c", DA);
    printf("%c", DB);
    printf("%c", DC);
    printf("%c", DD);
    printf("%c", '\n');
}

int main(void) {
    while (true) {
        clear();
        draw();
        delay(500);
    }
    return 0;
}