#include <iostream>
#include <stdlib.h>
#include <locale.h>
#include <string>
#include <algorithm>
#include <math.h>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    char a;
    long double b;

    unsigned char c_mask = 1;
    unsigned char c_ld_mask = 1;

    string str_a = "";
    string str_b = "";

    int c, d;

    cout << "Введите cимвол (тип char): ";
    if (!(cin >> a)) return 1;

    cout << "Введите число (тип long double): ";
    if (!(cin >> b)) return 1;

    for (size_t i = 0; i < sizeof(a) * 8; i++) {
        if ((a & c_mask) != 0) {
            str_a += "1";
        }
        else str_a += "0";
        c_mask *= 2;
    }

    union ld_to_c {
        long double ld;
        unsigned char arr[sizeof(long double)];
    };

    union ld_to_c un = {};
    un.ld = b;

    for (int j = 0; j < sizeof(b); j++) {
        for (size_t i = 0; i < 8; i++) {
            if ((un.arr[j] & c_ld_mask) != 0) {
                str_b += '1';
            }
            else str_b += '0';
            c_ld_mask *= 2;
        }
        c_ld_mask = 1;
    }
    reverse(str_a.begin(), str_a.end());
    reverse(str_b.begin(), str_b.end());

    cout << "Представление переменной типа char: " << str_a << endl;
    cout << "Представление переменной типа long double: " << str_b << endl;
    cout << endl;

    cout << "Введите старший разряд: ";
    if (!(cin >> c)) return 1;

    cout << "Введите количество разрядов (должно быть не больше старшего разряда): ";
    if (!(cin >> d)) return 1;

    if (c < 1 || c > (int)str_b.size() || d < 1 || d > c) {
        cout << "Неверный диапазон разрядов" << endl;
        return 1;
    }

    reverse(str_b.end() - c, str_b.end() - c + d);
    cout << endl;
    cout << "Зеркально отражены " << d << " бит, старший из которых " << c << "-й: ";
    cout << str_b << endl;

    int k = 0;
    for (int i = sizeof(long double) - 1; i >= 0; i--) {
        un.arr[i] = 0;
        for (int j = 0; j < 8; j++) {
            un.arr[i] = (un.arr[i] << 1) | (str_b[k] - '0');
            k++;
        }
    }

    cout << endl << "Полученное число: " << un.ld << endl;
    return 0;
}
