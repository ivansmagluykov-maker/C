
#define _CRT_SECURE_NO_WARNINGS
//#define FOR_DZ                          //Сборка для автотеста

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "ctype.h"
#include "errno.h"

#if defined(FOR_DZ)

#include "windows.h"
#include "io.h"

#endif

#define INPUT_FILE   "input.txt"            //<! Имя создаваемого файла
#define OUTPUT_FILE "output.txt"            //<! Имя BackUp копии
#define OUTPUT_BACKUP "old_output.txt"      //<! Имя BackUp копии

#define WHITE "\033[0m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[33m"
#define BLUE "\033[36m"

#define COUNT 3
#define MAX_LINE_LEN    4096        // Максимальная длина считываемой строки

#if defined(FOR_DZ)
    void enable_ansi_colors() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        GetConsoleMode(hOut, &dwMode);
        dwMode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
        SetConsoleMode(hOut, dwMode);
    }
#endif

    void trim_line(char *str) {
        if (str == NULL || *str == '\0') return;
        size_t len = strlen(str);
        if (len > 0 && str[len - 1] == '\n') {
            str[len - 1] = '\0';
        }
    }
    
    int is_num(const char *str) {
        if (str == NULL || *str == '\0') return 0;
            char *endptr;
            int out = strtol(str, &endptr, 10);
            if (*endptr == '\0' && errno != ERANGE) return out;
            else return -1;
    }
    
    void new_str(char *str, int size, int num) {
        if (str == NULL || size == 0) return;
        if (num == 0) return;
        if(num > 26) num = 26;
        
        char b = 'A';
        char a = '2';

        int _b = 0;
        int _a = 0;
        for(int i = 0; i < num; i++){

            if(i % 2 == 0 ) {
                str[i] = b + _b;
                _b++;
            }
            else {
                str[i] = a + _a;
                _a += 2;
                if(a + _a > 56) {_a = 0;}
            }
            if (i >= size - 1) break;
        }
    }

int main(int argc, char *argv[]) {
    #if defined(FOR_DZ)
        SetConsoleOutputCP(65001); // 65001 - UTF-8
        enable_ansi_colors();
    #endif

    if (argc > 2){
        printf(GREEN "Программа ожидает отсутствие аргументов или ввод входящего файла.\n" WHITE);
        printf(GREEN "Использование: %s <входной_файл> \n" WHITE, argv[0]);
        return 0;
    }

    if (argc == 2 && strcmp(argv[1], "-h") == 0) {
        printf(GREEN "Используйте файл для чтения конфигурации: %s <входной_файл>\n" WHITE, argv[0]);
        // Потом тут можно будет развернуть полноценный хелп.
        return 0;
    }

    FILE *check = fopen(OUTPUT_FILE, "r");
    if (check != NULL) {
        // Файл уже есть — закрываем и выходим, не трогаем его
        fclose(check);
        printf(GREEN "Выходной файл '%s' уже существует.\n" WHITE, OUTPUT_FILE);
        remove(OUTPUT_BACKUP);  // Игнорируем ошибку, если файла нет
        if (rename(OUTPUT_FILE, OUTPUT_BACKUP) == 0) {
            printf(GREEN "Старый файл сохранён как '%s'\n", OUTPUT_BACKUP);
        } else {
            printf(RED "Ошибка: не удалось переименовать файл\n" WHITE);
            return 1;
        }
    }

    FILE *output_file = fopen(OUTPUT_FILE, "w");
    if (output_file == NULL) {
        printf(RED "Ошибка: не удалось создать файл '%s'\n" WHITE, OUTPUT_FILE);
        return 1;
    }
    else{
        //Записываем в файл сведенья о кодировке UTF8
        //unsigned char bom[] = { 0xEF, 0xBB, 0xBF }; 
        //fwrite(bom, 1, sizeof(bom), cfg);
    }
    
    const char *input_name = (argc == 2) ? argv[1] : INPUT_FILE;

    FILE *input_file = fopen(input_name, "r");
    if (!input_file) {
        printf(RED "Ошибка открытия входного файла '%s'\n" WHITE, input_name);
        if (output_file) fclose(output_file);
        return 1;
    }
        
    char line[MAX_LINE_LEN];
    char tmp_str[MAX_LINE_LEN] ;
    memset(tmp_str, 0, MAX_LINE_LEN);
    

    fgets(line, sizeof(line), input_file);

    trim_line(line);

    int num = is_num(line);
    if (num < 0) {
        fclose(input_file);
        fclose(output_file);
        return 0;
    }
    //printf(RED "num=%d \n" WHITE, num);

    new_str(tmp_str, MAX_LINE_LEN, num);

    fputs(tmp_str, output_file);
    
    //printf("%s", tmp_str);

    fclose(input_file);
    fclose(output_file);
    return 0;
}

