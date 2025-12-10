#define _USE_MATH_DEFINES
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

class Figure {
protected:
    double x, y;
    double angle;
    double scale;
    bool isVisible;

public:
    Figure(double _x, double _y) : x(_x), y(_y), angle(0), scale(1.0), isVisible(false) {}

    virtual ~Figure() {}

    virtual void show() = 0;

    virtual void hide() {
        isVisible = false;
        cout << ">> Фігуру приховано." << endl;
    }

    void rotate(double d_angle) {
        angle += d_angle;
        while (angle >= 360) angle -= 360;
        while (angle < 0) angle += 360;
        cout << ">> Поворот на " << d_angle << " град. Кут: " << angle << endl;
        if (isVisible) show();
    }

    void move(double dx, double dy) {
        x += dx;
        y += dy;
        cout << ">> Переміщення. Центр: (" << x << ", " << y << ")" << endl;
        if (isVisible) show();
    }

    void setScale(double s) {
        if (s > 0) {
            scale = s;
            cout << ">> Масштаб: " << scale << endl;
            if (isVisible) show();
        }
        else {
            cout << ">> Помилка: масштаб має бути > 0!" << endl;
        }
    }
};

class Line : public Figure {
private:
    double length;

public:
    Line(double _x, double _y, double _length) : Figure(_x, _y), length(_length) {}

    void show() override {
        isVisible = true;

        double rad = angle * M_PI / 180.0;
        double currentLen = length * scale;

        double dx = (currentLen / 2.0) * cos(rad);
        double dy = (currentLen / 2.0) * sin(rad);

        double x1 = x - dx;
        double y1 = y - dy;
        double x2 = x + dx;
        double y2 = y + dy;

        cout << "\n--- ПРЯМА ---" << endl;
        cout << "Центр: (" << x << ", " << y << ")" << endl;
        cout << "Кут: " << angle << " град." << endl;
        cout << "Координати: "
            << "[" << fixed << setprecision(2) << x1 << ", " << y1 << "] - "
            << "[" << x2 << ", " << y2 << "]" << endl;
        cout << "-------------\n" << endl;
    }
};

int main() {
    setlocale(LC_ALL, "");

    double inX, inY, inLen;

    cout << "Введіть координати центру (x y): ";
    cin >> inX >> inY;
    cout << "Введіть довжину: ";
    cin >> inLen;

    Figure* myFigure = new Line(inX, inY, inLen);

    int choice;
    do {
        cout << "\nМЕНЮ:" << endl;
        cout << "1. Показати [show]" << endl;
        cout << "2. Приховати [hide]" << endl;
        cout << "3. Перемістити [move]" << endl;
        cout << "4. Повернути [rotate]" << endl;
        cout << "5. Масштаб" << endl;
        cout << "0. Вихід" << endl;
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: myFigure->show(); break;
        case 2: myFigure->hide(); break;
        case 3: {
            double dx, dy;
            cout << "Зміщення (dx dy): ";
            cin >> dx >> dy;
            myFigure->move(dx, dy);
            break;
        }
        case 4: {
            double da;
            cout << "Кут повороту: ";
            cin >> da;
            myFigure->rotate(da);
            break;
        }
        case 5: {
            double s;
            cout << "Новий масштаб: ";
            cin >> s;
            myFigure->setScale(s);
            break;
        }
        case 0: cout << "Вихід." << endl; break;
        default: cout << "Невірне введення." << endl;
        }

    } while (choice != 0);

    delete myFigure;
    return 0;
}