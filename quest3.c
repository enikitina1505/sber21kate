#include <stdio.h>
#include <stdlib.h>

int fibonacci(int n);

int main() {
    char input[100];
    int n;
    
    // Чтение строки из стандартного потока ввода
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("n/a\n");
        return 1;
    }
    
    // Проверка на корректность ввода
    char *endptr;
    n = (int)strtol(input, &endptr, 10);
    
    // Проверяем, что строка содержит только число и перевод строки
    if (*endptr != '\0' && *endptr != '\n') {
        printf("n/a\n");
        return 1;
    }
    
    // Проверяем, что число неотрицательное
    if (n < 0) {
        printf("n/a\n");
        return 1;
    }
    
    // Вычисляем и выводим n-ое число Фибоначчи
    printf("%d\n", fibonacci(n));
    
    return 0;
}

// Рекурсивная функция для вычисления n-го числа Фибоначчи
int fibonacci(int n) {
    // Базовые случаи
    if (n == 0) return 0;
    if (n == 1) return 1;
    
    // Рекурсивный вызов
    return fibonacci(n - 1) + fibonacci(n - 2);
}