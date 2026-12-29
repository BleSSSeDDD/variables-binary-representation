#include <iostream>
#include <bitset>
#include <climits>
#include <cstring>
#include <iomanip>
#include <limits>
#include <locale.h>
#include <string>
#include <algorithm>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    char a;
    long double b = 0;

    int c, d;

    cout << "Введите cимвол (тип char): ";
    if (!(cin >> a)) return 1;

    cout << "Введите число (тип long double): ";
    if (!(cin >> b)) return 1;

    using Byte = bitset<CHAR_BIT>;
    string str_a = Byte(static_cast<unsigned char>(a)).to_string();
    unsigned char bytes[sizeof(b)];
    memcpy(bytes, &b, sizeof(b));

    string str_b;
    for (size_t i = sizeof(b); i > 0; --i) {
        str_b += Byte(bytes[i - 1]).to_string();
    }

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

    for (size_t i = 0; i < sizeof(b); ++i) {
        bytes[sizeof(b) - 1 - i] = static_cast<unsigned char>(Byte(str_b, i * CHAR_BIT, CHAR_BIT).to_ulong());
    }
    memcpy(&b, bytes, sizeof(b));

    cout << endl << "Полученное число: " << setprecision(numeric_limits<long double>::max_digits10) << b << endl;
    return 0;
}
