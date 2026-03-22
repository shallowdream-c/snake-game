#include <iostream>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <fstream>
#include <algorithm>

using namespace std;

int speed = 200;
int difficulty = 2;
int level = 1;
string currentUser;

enum GameState { MENU, PLAYING, GAMEOVER };
GameState gameState = MENU;

int score = 0;
char direction = 'd';

const int width = 20;
const int height = 10;

struct Point { int x, y; };
vector<Point> snake;

struct Food { int x, y, type; };
Food food;

// 固定障碍物
vector<Point> walls = { {5,3},{6,3},{7,3},{8,3},{12,6},{13,6},{14,6} };

//注册 登陆
void registerUser() {
    string username, password;
    cout << "====== REGISTER ======" << endl;
    cout << "Username: ";
    cin >> username;

    // 检查用户名是否已存在
    ifstream checkFile("users.txt");
    string u, p;
    while (checkFile >> u >> p) {
        if (u == username) {
            cout << "Username already exists! Please choose another.\n";
            return;
        }
    }
    checkFile.close();

    cout << "Password: ";
    cin >> password;

    ofstream file("users.txt", ios::app);
    file << username << " " << password << endl;

    cout << "Register Success!" << endl;
}

bool login() {
    string username, password;
    cout << "====== LOGIN ======" << endl;
    cout << "Username: "; cin >> username;
    cout << "Password: "; cin >> password;

    ifstream file("users.txt");
    string u, p;
    while (file >> u >> p) {
        if (u == username && p == password) {
            currentUser = username;
            return true;
        }
    }
    return false;
}

void changePassword() {
    string oldPass, newPass;
    cout << "Enter old password: ";
    cin >> oldPass;

    ifstream file("users.txt");
    vector<pair<string, string>> users;

    string u, p;
    bool found = false;

    while (file >> u >> p) {
        if (u == currentUser && p == oldPass) {
            found = true;
            cout << "Enter new password: ";
            cin >> newPass;
            users.push_back({ u, newPass });
        }
        else {
            users.push_back({ u, p });
        }
    }
    file.close();

    if (!found) {
        cout << "Wrong password!\n";
        return;
    }

    ofstream out("users.txt");
    for (auto& user : users)
        out << user.first << " " << user.second << endl;

    cout << "Password changed successfully!\n";
}

// 光标移动
void gotoXY(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 排行榜结构
struct Rank { string user; int score; };

vector<Rank> loadScores() {
    vector<Rank> scores;
    ifstream file("score.txt");
    Rank r;
    while (file >> r.user >> r.score) scores.push_back(r);
    return scores;
}

void saveScore(int s) {
    ofstream file("score.txt", ios::app);
    file << currentUser << " " << s << endl;
}

void showHighScore() {
    vector<Rank> scores = loadScores();
    sort(scores.begin(), scores.end(), [](Rank a, Rank b) { return a.score > b.score; });
    cout << "==== TOP 5 ====" << endl;
    for (int i = 0; i < scores.size() && i < 5; i++)
        cout << i + 1 << ". " << scores[i].user << " " << scores[i].score << endl;
}

// 食物生成
void generateFood() {
    while (true) {
        food.x = rand() % (width - 2) + 1;
        food.y = rand() % (height - 2) + 1;
        food.type = rand() % 3;
        bool ok = true;
        for (auto s : snake) if (s.x == food.x && s.y == food.y) ok = false;
        for (auto w : walls) if (w.x == food.x && w.y == food.y) ok = false;
        if (ok) break;
    }
}

// 初始化蛇
void initSnake() {
    snake.clear();
    snake.push_back({ 10,5 });
    snake.push_back({ 9,5 });
    snake.push_back({ 8,5 });
}

// 移动蛇
void moveSnake() {
    if (score >= 5) { level = 2; speed = max(speed - 30, 50); }
    if (score >= 10) { level = 3; speed = max(speed - 30, 50); }

    Point head = snake[0];
    if (direction == 'w') head.y--;
    if (direction == 's') head.y++;
    if (direction == 'a') head.x--;
    if (direction == 'd') head.x++;

    snake.insert(snake.begin(), head);

    if (head.x == food.x && head.y == food.y) {
        if (food.type == 0) score++;
        else if (food.type == 1 && speed > 50) speed -= 20;
        else if (food.type == 2) speed += 20;
        generateFood();
    }
    else snake.pop_back();
}

// 撞墙/自撞/障碍
bool checkCollision() {
    Point head = snake[0];
    if (head.x <= 0 || head.x >= width - 1 || head.y <= 0 || head.y >= height - 1) return true;
    for (int i = 1; i < snake.size(); i++) if (head.x == snake[i].x && head.y == snake[i].y) return true;
    for (auto w : walls) if (head.x == w.x && head.y == w.y) return true;
    return false;
}

// 画地图
void drawMap(bool blink = false) {
    gotoXY(0, 0);
    cout << "Score: " << score << "  Level: " << level << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            bool printed = false;

            // 墙
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 8);
                cout << "#";
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                continue;
            }

            // 蛇
            for (int k = 0; k < snake.size(); k++) {
                if (snake[k].x == j && snake[k].y == i) {
                    if (k == 0) {
                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), blink ? 15 : 10); // 蛇头闪烁
                        if (direction == 'w') cout << "^";
                        else if (direction == 's') cout << "v";
                        else if (direction == 'a') cout << "<";
                        else cout << ">";
                    }
                    else {
                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
                        cout << "o";
                    }
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                    printed = true;
                }
            }
            if (printed) continue;

            // 障碍
            for (auto w : walls) {
                if (w.x == j && w.y == i) {
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14);
                    cout << "X";
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                    printed = true;
                    break;
                }
            }
            if (printed) continue;

            // 食物
            if (food.x == j && food.y == i) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
                if (food.type == 0) cout << "*";
                else if (food.type == 1) cout << ">";
                else cout << "<";
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                continue;
            }

            cout << " ";
        }
        cout << endl;
    }
}

int main() {
    srand(time(0));

    // 登录/注册
    while (true) {
        cout << "1.Login" << endl;
        cout << "2.Register" << endl;
        int choice; cin >> choice;

        if (choice == 1) {
            if (login()) {
                cout << "Welcome " << currentUser << endl;

                int option;
                cout << "\n1. Start Game\n";
                cout << "2. Change Password\n";
                cout << "Select: ";
                cin >> option;

                if (option == 2) {
                    changePassword();
                }

                Sleep(1000);
                break;
            }
            else cout << "Login Failed!" << endl;
        }
        else if (choice == 2) registerUser();
    }

    // 游戏主循环
    system("cls");
    cout << "Select Difficulty:" << endl;
    cout << "1 Easy" << endl;
    cout << "2 Normal" << endl;
    cout << "3 Hard" << endl;
    int diff; cin >> diff;
    if (diff == 1) speed = 250; else if (diff == 2) speed = 200; else speed = 120;

    initSnake();
    generateFood();
    gameState = PLAYING;

    bool blink = false;
    int blinkCounter = 0;

    while (true) {
        drawMap(blink);

        // 蛇头闪烁计数
        blinkCounter++;
        if (blinkCounter % 5 == 0) blink = !blink;

        // 方向控制，不能反向
        if (_kbhit()) {
            char key = _getch();
            if (key == 'w' && direction != 's') direction = 'w';
            if (key == 's' && direction != 'w') direction = 's';
            if (key == 'a' && direction != 'd') direction = 'a';
            if (key == 'd' && direction != 'a') direction = 'd';
        }

        moveSnake();

        if (checkCollision()) {
            saveScore(score);
            system("cls");
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
            cout << "      GAME OVER" << endl;
            cout << "      Score: " << score << endl << endl;
            showHighScore();
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);

            cout << "\nPress R to restart..." << endl;
            while (true) {
                if (_kbhit() && _getch() == 'r') {
                    score = 0; level = 1; direction = 'd';
                    initSnake(); generateFood();
                    system("cls");
                    break;
                }
            }
        }

        Sleep(speed);
        system("cls");
    }
}#include <iostream>
#include <vector>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <fstream>
#include <algorithm>

using namespace std;

int speed = 200;
int difficulty = 2;
int level = 1;
string currentUser;

enum GameState { MENU, PLAYING, GAMEOVER };
GameState gameState = MENU;

int score = 0;
char direction = 'd';

const int width = 20;
const int height = 10;

struct Point { int x, y; };
vector<Point> snake;

struct Food { int x, y, type; };
Food food;

// 固定障碍物
vector<Point> walls = { {5,3},{6,3},{7,3},{8,3},{12,6},{13,6},{14,6} };

//注册 登陆
void registerUser() {
    string username, password;
    cout << "====== REGISTER ======" << endl;
    cout << "Username: ";
    cin >> username;

    // 检查用户名是否已存在
    ifstream checkFile("users.txt");
    string u, p;
    while (checkFile >> u >> p) {
        if (u == username) {
            cout << "Username already exists! Please choose another.\n";
            return;
        }
    }
    checkFile.close();

    cout << "Password: ";
    cin >> password;

    ofstream file("users.txt", ios::app);
    file << username << " " << password << endl;

    cout << "Register Success!" << endl;
}

bool login() {
    string username, password;
    cout << "====== LOGIN ======" << endl;
    cout << "Username: "; cin >> username;
    cout << "Password: "; cin >> password;

    ifstream file("users.txt");
    string u, p;
    while (file >> u >> p) {
        if (u == username && p == password) {
            currentUser = username;
            return true;
        }
    }
    return false;
}

void changePassword() {
    string oldPass, newPass;
    cout << "Enter old password: ";
    cin >> oldPass;

    ifstream file("users.txt");
    vector<pair<string, string>> users;

    string u, p;
    bool found = false;

    while (file >> u >> p) {
        if (u == currentUser && p == oldPass) {
            found = true;
            cout << "Enter new password: ";
            cin >> newPass;
            users.push_back({ u, newPass });
        }
        else {
            users.push_back({ u, p });
        }
    }
    file.close();

    if (!found) {
        cout << "Wrong password!\n";
        return;
    }

    ofstream out("users.txt");
    for (auto& user : users)
        out << user.first << " " << user.second << endl;

    cout << "Password changed successfully!\n";
}

// 光标移动
void gotoXY(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 排行榜结构
struct Rank { string user; int score; };

vector<Rank> loadScores() {
    vector<Rank> scores;
    ifstream file("score.txt");
    Rank r;
    while (file >> r.user >> r.score) scores.push_back(r);
    return scores;
}

void saveScore(int s) {
    ofstream file("score.txt", ios::app);
    file << currentUser << " " << s << endl;
}

void showHighScore() {
    vector<Rank> scores = loadScores();
    sort(scores.begin(), scores.end(), [](Rank a, Rank b) { return a.score > b.score; });
    cout << "==== TOP 5 ====" << endl;
    for (int i = 0; i < scores.size() && i < 5; i++)
        cout << i + 1 << ". " << scores[i].user << " " << scores[i].score << endl;
}

// 食物生成
void generateFood() {
    while (true) {
        food.x = rand() % (width - 2) + 1;
        food.y = rand() % (height - 2) + 1;
        food.type = rand() % 3;
        bool ok = true;
        for (auto s : snake) if (s.x == food.x && s.y == food.y) ok = false;
        for (auto w : walls) if (w.x == food.x && w.y == food.y) ok = false;
        if (ok) break;
    }
}

// 初始化蛇
void initSnake() {
    snake.clear();
    snake.push_back({ 10,5 });
    snake.push_back({ 9,5 });
    snake.push_back({ 8,5 });
}

// 移动蛇
void moveSnake() {
    if (score >= 5) { level = 2; speed = max(speed - 30, 50); }
    if (score >= 10) { level = 3; speed = max(speed - 30, 50); }

    Point head = snake[0];
    if (direction == 'w') head.y--;
    if (direction == 's') head.y++;
    if (direction == 'a') head.x--;
    if (direction == 'd') head.x++;

    snake.insert(snake.begin(), head);

    if (head.x == food.x && head.y == food.y) {
        if (food.type == 0) score++;
        else if (food.type == 1 && speed > 50) speed -= 20;
        else if (food.type == 2) speed += 20;
        generateFood();
    }
    else snake.pop_back();
}

// 撞墙/自撞/障碍
bool checkCollision() {
    Point head = snake[0];
    if (head.x <= 0 || head.x >= width - 1 || head.y <= 0 || head.y >= height - 1) return true;
    for (int i = 1; i < snake.size(); i++) if (head.x == snake[i].x && head.y == snake[i].y) return true;
    for (auto w : walls) if (head.x == w.x && head.y == w.y) return true;
    return false;
}

// 画地图
void drawMap(bool blink = false) {
    gotoXY(0, 0);
    cout << "Score: " << score << "  Level: " << level << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            bool printed = false;

            // 墙
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 8);
                cout << "#";
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                continue;
            }

            // 蛇
            for (int k = 0; k < snake.size(); k++) {
                if (snake[k].x == j && snake[k].y == i) {
                    if (k == 0) {
                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), blink ? 15 : 10); // 蛇头闪烁
                        if (direction == 'w') cout << "^";
                        else if (direction == 's') cout << "v";
                        else if (direction == 'a') cout << "<";
                        else cout << ">";
                    }
                    else {
                        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
                        cout << "o";
                    }
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                    printed = true;
                }
            }
            if (printed) continue;

            // 障碍
            for (auto w : walls) {
                if (w.x == j && w.y == i) {
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 14);
                    cout << "X";
                    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                    printed = true;
                    break;
                }
            }
            if (printed) continue;

            // 食物
            if (food.x == j && food.y == i) {
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
                if (food.type == 0) cout << "*";
                else if (food.type == 1) cout << ">";
                else cout << "<";
                SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
                continue;
            }

            cout << " ";
        }
        cout << endl;
    }
}

int main() {
    srand(time(0));

    // 登录/注册
    while (true) {
        cout << "1.Login" << endl;
        cout << "2.Register" << endl;
        int choice; cin >> choice;

        if (choice == 1) {
            if (login()) {
                cout << "Welcome " << currentUser << endl;

                int option;
                cout << "\n1. Start Game\n";
                cout << "2. Change Password\n";
                cout << "Select: ";
                cin >> option;

                if (option == 2) {
                    changePassword();
                }

                Sleep(1000);
                break;
            }
            else cout << "Login Failed!" << endl;
        }
        else if (choice == 2) registerUser();
    }

    // 游戏主循环
    system("cls");
    cout << "Select Difficulty:" << endl;
    cout << "1 Easy" << endl;
    cout << "2 Normal" << endl;
    cout << "3 Hard" << endl;
    int diff; cin >> diff;
    if (diff == 1) speed = 250; else if (diff == 2) speed = 200; else speed = 120;

    initSnake();
    generateFood();
    gameState = PLAYING;

    bool blink = false;
    int blinkCounter = 0;

    while (true) {
        drawMap(blink);

        // 蛇头闪烁计数
        blinkCounter++;
        if (blinkCounter % 5 == 0) blink = !blink;

        // 方向控制，不能反向
        if (_kbhit()) {
            char key = _getch();
            if (key == 'w' && direction != 's') direction = 'w';
            if (key == 's' && direction != 'w') direction = 's';
            if (key == 'a' && direction != 'd') direction = 'a';
            if (key == 'd' && direction != 'a') direction = 'd';
        }

        moveSnake();

        if (checkCollision()) {
            saveScore(score);
            system("cls");
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
            cout << "      GAME OVER" << endl;
            cout << "      Score: " << score << endl << endl;
            showHighScore();
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);

            cout << "\nPress R to restart..." << endl;
            while (true) {
                if (_kbhit() && _getch() == 'r') {
                    score = 0; level = 1; direction = 'd';
                    initSnake(); generateFood();
                    system("cls");
                    break;
                }
            }
        }

        Sleep(speed);
        system("cls");
    }
}