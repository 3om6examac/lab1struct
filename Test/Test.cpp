#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#include <cstring>
#include <locale.h>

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

TEST_CASE("Тесты обработки массива символов", "[char_array_processing]") {
    setlocale(LC_ALL, "rus");

    SECTION("За чётными цифрами должен следовать символ '++'") {
        char str1[1000] = "a2b";
        int len1 = 3;
        processCharArray(str1, len1);
        char result1[1000] = "a2++b";
        REQUIRE(strncmp(str1, result1, len1) == 0);

        char str2[1000] = "4test";
        int len2 = 5;
        processCharArray(str2, len2);
        char result2[1000] = "4++test";
        REQUIRE(strncmp(str2, result2, len2) == 0);
    }

    SECTION("Нечётные цифры следует удалить") {
        char str1[1000] = "a3b";
        int len1 = 3;
        processCharArray(str1, len1);
        char result1[1000] = "ab";
        REQUIRE(strncmp(str1, result1, len1) == 0);

        char str2[1000] = "1hello";
        int len2 = 6;
        processCharArray(str2, len2);
        char result2[1000] = "hello";
        REQUIRE(strncmp(str2, result2, len2) == 0);
    }

    SECTION("Обработка смешанных цифр") {
        char str1[1000] = "a1b2c3d4e";
        int len1 = 9;
        processCharArray(str1, len1);
        char result1[1000] = "ab2++cd4++e";
        REQUIRE(strncmp(str1, result1, len1) == 0);

        char str2[1000] = "135246";
        int len2 = 6;
        processCharArray(str2, len2);
        char result2[1000] = "2++4++6";
        REQUIRE(strncmp(str2, result2, len2) == 0);
    }

    SECTION("Никаких цифр не должно быть в строке") {
        char str1[1000] = "hello world";
        int len1 = 11;
        processCharArray(str1, len1);
        char result1[1000] = "hello world";
        REQUIRE(strncmp(str1, result1, len1) == 0);

        char str2[1000] = "abc";
        int len2 = 3;
        processCharArray(str2, len2);
        char result2[1000] = "abc";
        REQUIRE(strncmp(str2, result2, len2) == 0);
    }

    SECTION("Пустая строка должна оставаться пустой") {
        char str1[1000] = "";
        int len1 = 0;
        processCharArray(str1, len1);
        REQUIRE(len1 == 0);
    }

    SECTION("Однозначные числа") {
        char str1[1000] = "2";
        int len1 = 1;
        processCharArray(str1, len1);
        char result1[1000] = "2";
        REQUIRE(strncmp(str1, result1, len1) == 0);

        char str2[1000] = "3";
        int len2 = 1;
        processCharArray(str2, len2);
        REQUIRE(len2 == 0);
    }

    SECTION("Цифры на границах") {
        char str1[1000] = "2abc";
        int len1 = 4;
        processCharArray(str1, len1);
        char result1[1000] = "2++abc";
        REQUIRE(strncmp(str1, result1, len1) == 0);

        char str2[1000] = "abc2";
        int len2 = 4;
        processCharArray(str2, len2);
        char result2[1000] = "abc2";
        REQUIRE(strncmp(str2, result2, len2) == 0);
    }
}