#include <iostream>
#include <cstring>
#include <locale.h>

using namespace std;

void processCharArray(char str[], int& length) {
    int i = 0;

    while (i < length) {
        if (str[i] >= '0' && str[i] <= '9') {
            if ((str[i] - '0') % 2 == 0) {
                if (i != length - 1) {
                    for (int j = length + 1; j > i + 1; j--) {
                        str[j] = str[j - 2];
                    }
                    str[i + 1] = '+';
                    str[i + 2] = '+';
                    length += 2;
                    i += 2;
                }
            }
            else {
                for (int j = i; j < length - 1; j++) {
                    str[j] = str[j + 1];
                }
                length--;
                continue;
            }
        }
        i++;
    }
}

int main() {
    setlocale(LC_ALL, "rus");
    const int MAX_SIZE = 1000;
    char str[MAX_SIZE];
    int actualLength = 0;

    cout << "¬ведите строку: ";

    char ch;
    int index = 0;
    while (index < MAX_SIZE - 1) {
        ch = cin.get();
        if (ch == '\n') break;
        str[index++] = ch;
    }
    str[index] = '\0';
    actualLength = index;


    processCharArray(str, actualLength);

    cout << "–езультат: ";
    for (int i = 0; i < actualLength; i++) {
        cout << str[i];
    }
    cout << endl;

    return 0;
}