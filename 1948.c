#include <stdio.h>
#include <stdlib.h>

// Функция для проверки, делится ли число a на b без остатка (через вычитание)
int is_divisible(int a, int b) {
    if (b == 0) return 0;
    if (a < 0) a = -a;  // Работаем с модулем числа
    if (b < 0) b = -b;
    
    int temp = a;
    while (temp >= b) {
        temp -= b;
    }
    return (temp == 0);
}

// Функция для нахождения наибольшего простого делителя
int largest_prime_divisor(int n) {
    if (n < 0) n = -n;  // Берем модуль числа
    if (n <= 1) return -1;  // Ошибка: нет простых делителей
    
    int largest = -1;
    int original_n = n;
    
    // Проверяем делитель 2 отдельно
    if (is_divisible(n, 2)) {
        largest = 2;
        // Удаляем все множители 2 через вычитание
        while (is_divisible(n, 2)) {
            int temp = n;
            int count = 0;
            while (temp >= 2) {
                temp -= 2;
                count++;
            }
            n = count;
        }
    }
    
    // Проверяем нечетные делители от 3 до sqrt(n)
    int divisor = 3;
    while (divisor * divisor <= original_n && divisor <= n) {
        if (is_divisible(n, divisor)) {
            largest = divisor;
            // Удаляем все множители divisor
            while (is_divisible(n, divisor)) {
                int temp = n;
                int count = 0;
                while (temp >= divisor) {
                    temp -= divisor;
                    count++;
                }
                n = count;
            }
        }
        divisor += 2;  // Переходим к следующему нечетному числу
    }
    
    // Если осталось число больше 1, то оно само является простым делителем
    if (n > 1) {
        largest = n;
    }
    
    return largest;
}

int main() {
    int a;
    
    // Ввод числа
    if (scanf("%d", &a) != 1) {
        printf("n/a\n");
        return 1;
    }
    
    // Поиск наибольшего простого делителя
    int result = largest_prime_divisor(a);
    
    // Вывод результата
    if (result == -1) {
        printf("n/a\n");
    } else {
        printf("%d\n", result);
    }
    
    return 0;
}