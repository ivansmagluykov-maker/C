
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
#define TMP_CAP (MAX_LINE_LEN * COUNT + 64) 

#if defined(FOR_DZ)
    void enable_ansi_colors() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        GetConsoleMode(hOut, &dwMode);
        dwMode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
        SetConsoleMode(hOut, dwMode);
    }
#endif

//void enable_ansi_colors();

int main(int argc, char *argv[]) {
    #if defined(FOR_DZ)
        SetConsoleOutputCP(65001); // 65001 - UTF-8
        enable_ansi_colors();
    #endif

    if (argc > 2){
        //printf(GREEN "Программа ожидает отсутствие аргументов или ввод входящего файла.\n" WHITE);
        //printf(GREEN "Использование: %s <входной_файл> \n" WHITE, argv[0]);
        return 0;
    }

    if (argc == 2 && strcmp(argv[1], "-h") == 0) {
        //printf(GREEN "Используйте файл для чтения конфигурации: %s <входной_файл>\n" WHITE, argv[0]);
        // Потом тут можно будет развернуть полноценный хелп.
        return 0;
    }

    FILE *check = fopen(OUTPUT_FILE, "r");
    if (check != NULL) {
        // Файл уже есть — закрываем и выходим, не трогаем его
        fclose(check);
        //printf(GREEN "Выходной файл '%s' уже существует.\n" WHITE, OUTPUT_FILE);
        remove(OUTPUT_BACKUP);  // Игнорируем ошибку, если файла нет
        if (rename(OUTPUT_FILE, OUTPUT_BACKUP) == 0) {
            //printf(GREEN "Старый файл сохранён как '%s'\n", OUTPUT_BACKUP);
        } else {
            //printf(RED "Ошибка: не удалось переименовать файл\n" WHITE);
            return 1;
        }
    }

    FILE *output_file = fopen(OUTPUT_FILE, "w");
    if (output_file == NULL) {
        //printf(RED "Ошибка: не удалось создать файл '%s'\n" WHITE, OUTPUT_FILE);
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
        //printf(RED "Ошибка открытия входного файла '%s'\n" WHITE, input_name);
        if (output_file) fclose(output_file);
        return 1;
    }
        
    char line[MAX_LINE_LEN];
    
    //printf(WHITE"");
    char tmp_str[TMP_CAP];
    memset(tmp_str, 0, MAX_LINE_LEN);

    while (fgets(line, sizeof(line), input_file)){
        int written = 0;
        int written_s = 0;
        size_t pos = 0;
        
        line[strcspn(line, "\r\n")] = '\0';
        written_s = (int)strlen(line);
        for(int i = 0; i < COUNT; i++ ){
            
            char *separator = (i + 1 < COUNT) ? ", " : " ";

            written = snprintf(tmp_str + pos, TMP_CAP - pos, "%s%s", line, separator);
            if (written < 0) break;
            if ((size_t)written >= TMP_CAP - pos) { pos = TMP_CAP - 1; break; }
            pos += (size_t)written;
        }
        snprintf(tmp_str + pos, TMP_CAP - pos, "%d\n", written_s);

        /* 
        int b_count = 0;
        for(int i = 0; i < MAX_LINE_LEN; i++){
            if(tmp_str[i] != 0) b_count++;
        }
        
        printf(GREEN "Обработка завершена. Строк обработано: %d.\n" WHITE, counter_strings);
        printf(GREEN "Символов в строке: %d.\n" WHITE, written_s);
        printf(GREEN "Длинна выводимой строки: %d.\n" WHITE, b_count);
        printf(GREEN "Записанная строка + 5 символов из буфера: " WHITE); 
        int len = b_count + 5;
        for(int i = 0; i < len; i++) printf(YELLOW "0x%02x " WHITE, tmp_str[i]);
        */
        fputs(tmp_str, output_file);
    } 
    //printf("\n");
    fclose(input_file);
    fclose(output_file);
    
    return 0;
}



 