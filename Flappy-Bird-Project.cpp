#include <iostream>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>
using namespace std;
const int winWidth = 70;
const int screenWidth = 90;
const int screenHeight = 26;
const int gapSize = 7;

HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
COORD cursorPos;
void playGame();
void showInstructions();
void drawBorder();
void createPipe(int index);
void updateGameScore();
void drawBirdShape();
void drawPipeShape(int index);
int checkCollision();
void showGameOver();
void eraseBird();
void erasePipe(int index);
void setCursor(bool visible, DWORD size);
void gotoxy(int x, int y);


int pipePosition[3];
int gapPosition[3];
int pipeActive[3];

char birdShape[2][6] = {
    {'/', '-', '-', 'o', '\\', ' '},
    {'|', ' ', ' ', '_', ' ', '>'}
};

int birdY = 6;
int score = 0;


int main() {
    setCursor(false, 0);
    srand((unsigned)time(NULL));

    while (true) {
        system("cls");

        SetConsoleTextAttribute(console, 14); 
        gotoxy(10, 5); 
		cout << " -------------------------- ";
        gotoxy(10, 6); 
		cout << " |      Flappy Bird       | ";
        gotoxy(10, 7); 
		cout << " -------------------------- ";

        SetConsoleTextAttribute(console, 11); 
        gotoxy(10, 9);  
		cout << "1. Start Game";
        gotoxy(10, 10);
		 cout << "2. Instructions";
        gotoxy(10, 11); 
		cout << "3. Quit";

        SetConsoleTextAttribute(console, 7); 
        gotoxy(10, 13); 
		cout << "Select option: ";
        char option = getche();

        if (option == '1')
		{
		  playGame();
	}
        else if (option == '2')
		{
		  showInstructions();
	}
        else if
		
		  (option == '3') exit(0);
    
}
    return 0;
}


void playGame() {
    birdY = 6;
    score = 0;

    pipeActive[0] = 1;
    pipeActive[1] = 0;
    pipePosition[0] = pipePosition[1] = 4;

    system("cls");
    drawBorder();
    createPipe(0);
    updateGameScore();

    gotoxy(winWidth + 5, 2); 
	 cout << "FLAPPY BIRD";
    gotoxy(winWidth + 6, 4);  
	cout << "----------";
    gotoxy(winWidth + 6, 6);  
	cout << "----------";
    gotoxy(winWidth + 7, 12); 
	cout << "Control ";
    gotoxy(winWidth + 7, 13); 
	cout << "-------- ";
    gotoxy(winWidth + 2, 14); 
	cout << " Spacebar = jump";

    gotoxy(10, 5); 
	cout << "Press any key to start";
    getch();
    gotoxy(10, 5);
	 cout << "                      ";

    while (true) {
        if (kbhit()) {
            char key = getch();
            if (key == 32) {
                if (birdY > 3) {
                    birdY -= 3;
                    Beep(1000, 50); 
                }
            }
            if (key == 27) {
                break;
            }
        }

        drawBirdShape();
        drawPipeShape(0);
        drawPipeShape(1);

        if (checkCollision() == 1) {
            showGameOver();
            return;
        }

        Sleep(100);
        eraseBird();
        erasePipe(0);
        erasePipe(1);

        birdY += 1;

        if (birdY > screenHeight - 2) {
            showGameOver();
            return;
        }

        if (pipeActive[0] == 1)
            pipePosition[0] += 2;

        if (pipeActive[1] == 1)
            pipePosition[1] += 2;

        if (pipePosition[0] >= 40 && pipePosition[0] < 42) {
            pipeActive[1] = 1;
            pipePosition[1] = 4;
            createPipe(1);
        }

        if (pipePosition[0] > 68) {
            score++;
            Beep(800, 100); 
            updateGameScore();
            pipeActive[1] = 0;
            pipePosition[0] = pipePosition[1];
            gapPosition[0] = gapPosition[1];
        }
    }
}

void drawBorder() {
    for (int i = 0; i < screenWidth; i++) {
        gotoxy(i, 0);
		 cout << "||";
        gotoxy(i, screenHeight); 
		cout << "||";
    }

    for (int i = 0; i < screenHeight; i++) {
        gotoxy(0, i);
		 cout << "||";
        gotoxy(screenWidth, i);
		 cout << "||";
    }

    for (int i = 0; i < screenHeight; i++) {
        gotoxy(winWidth, i);
		 cout << "||";
    }
}


void createPipe(int index) {
    gapPosition[index] = 3 + rand() % 14;
}


void updateGameScore() {
    gotoxy(winWidth + 7, 5);
    SetConsoleTextAttribute(console, 10); 
    cout << "Score: " << score << endl;
    SetConsoleTextAttribute(console, 7);
}


void drawBirdShape() {
    SetConsoleTextAttribute(console, 12); 
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            gotoxy(j + 2, i + birdY); cout << birdShape[i][j];
        }
    }
    SetConsoleTextAttribute(console, 7);
}


void drawPipeShape(int index) {
    if (pipeActive[index]) {
        SetConsoleTextAttribute(console, 2); 
        for (int i = 0; i < gapPosition[index]; i++) {
            gotoxy(winWidth - pipePosition[index], i + 1); 
			cout << "*";
        }
        for (int i = gapPosition[index] + gapSize; i < screenHeight - 1; i++) {
            gotoxy(winWidth - pipePosition[index], i + 1); 
			cout << "*";
        }
        SetConsoleTextAttribute(console, 7);
    }
}


int checkCollision() {
    if (pipePosition[0] >= 61) {
        if (birdY < gapPosition[0] || birdY > gapPosition[0] + gapSize) {
            return 1;
        }
    }
    return 0;
}


void showGameOver() {
    system("cls");
    Beep(300, 500);
    SetConsoleTextAttribute(console, 4); 
    cout << endl;
    cout << "\t--------------------------" << endl;
    cout << "\t-------- Game Over -------" << endl;
    cout << "\t--------------------------" << endl << endl;
    SetConsoleTextAttribute(console, 7);
    cout << "\tPress any key to return to menu.";
    getch();
}


void eraseBird() {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 6; j++) {
            gotoxy(j + 2, i + birdY); cout << " ";
        }
    }
}


void erasePipe(int index) {
    if (pipeActive[index]) {
        for (int i = 0; i < gapPosition[index]; i++) {
            gotoxy(winWidth - pipePosition[index], i + 1); cout << " ";
        }
        for (int i = gapPosition[index] + gapSize; i < screenHeight - 1; i++) {
            gotoxy(winWidth - pipePosition[index], i + 1); cout << " ";
        }
    }
}


void showInstructions() {
    system("cls");
    cout << "Instructions"<<endl;
    cout << "----------------"<<endl;
    cout << "Press SPACEBAR to make the bird fly"<<endl;
    cout << "Avoid hitting the pipes"<<endl;
    cout<<endl;
    cout << "Press any key to return to menu";
    getch();
}
 

void setCursor(bool visible, DWORD size) {
    if (size == 0) size = 20;

    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.bVisible = visible;
    cursorInfo.dwSize = size;
    SetConsoleCursorInfo(console, &cursorInfo);
}


void gotoxy(int x, int y) {
    cursorPos.X = x;
    cursorPos.Y = y;
    SetConsoleCursorPosition(console, cursorPos);
}

