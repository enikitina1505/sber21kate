// src/char_decode.c
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void encode(const char *str) {
    int first = 1;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (!first) {
            printf(" ");
        }
        
        // Выводим двухсимвольное шестнадцатеричное представление
        printf("%02X", (unsigned char)str[i]);
        first = 0;
    }
    printf("\n");
}

void decode(const char *str) {
    const char *ptr = str;
    int first = 1;
    
    while (*ptr != '\0') {
        // Пропускаем пробелы
        while (*ptr == ' ') {
            ptr++;
        }
        
        if (*ptr == '\0') {
            break;
        }
        
        // Проверяем, что есть хотя бы 2 символа для hex
        if (*(ptr + 1) == '\0' || *(ptr + 1) == ' ') {
            printf("n/a\n");
            return;
        }
        
        // Проверяем, что оба символа - шестнадцатеричные цифры
        if (!isxdigit(*ptr) || !isxdigit(*(ptr + 1))) {
            printf("n/a\n");
            return;
        }
        
        // Конвертируем два hex символа в один байт
        char hex[3] = {ptr[0], ptr[1], '\0'};
        unsigned int value;
        sscanf(hex, "%x", &value);
        
        if (!first) {
            printf(" ");
        }
        printf("%c", (char)value);
        first = 0;
        
        ptr += 2;  // Пропускаем два обработанных hex символа
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("n/a\n");
        return 1;
    }
    
    int mode;
    if (strcmp(argv[1], "0") == 0) {
        mode = 0;
    } else if (strcmp(argv[1], "1") == 0) {
        mode = 1;
    } else {
        printf("n/a\n");
        return 1;
    }
    
    if (mode == 0) {
        encode(argv[2]);
    } else {
        decode(argv[2]);
    }
    
    return 0;
}