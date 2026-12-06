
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
    
    if (fseek(input_file, 0, SEEK_END) != 0) {
        printf(RED "Файл '%s' пустой \n" WHITE, input_name);
        fclose(input_file);
        fclose(output_file);
        return 1;
    }

/*     char line[MAX_LINE_LEN];
    memset(line, 0, MAX_LINE_LEN);
    fgets(line, sizeof(line), input_file); */

    

    char tmp_str[MAX_LINE_LEN] ;
    memset(tmp_str, 0, MAX_LINE_LEN);
    int position[1000];
      
    int end_char = 0;
    int new_char = 0;
    int i = -1;
    long pos = 0;
    while(1){
        fseek(input_file, i, SEEK_END);
        end_char = fgetc(input_file);
        pos = ftell(input_file);
        if(pos == 0) break;
        if(isalpha(end_char) != 0) break;
        printf("Текущая позиция: %ld байт. Символ %c \n", pos, end_char);
        printf("i = %i \n", i);    
        i--;
    }
    
    fseek(input_file, 0, SEEK_SET);
    int j = 0;
    int p = 0;
    do{
        if(p >= pos - 1) break;
        long pos_new = ftell(input_file);   
        new_char = fgetc(input_file);
        //printf( RED "%d = new_char %c %ld \n" WHITE, p, new_char, pos);
        if(new_char == end_char){
            position[j] = pos_new;
            j++;
        }
        p++;
    }
    while(new_char != EOF);
    
    //printf("j = %d \n", j);
    
    int written = 0;
    int f_pos = 0;
    for(int i = 0; i < j; i++) {
        f_pos += written;
        written = snprintf(tmp_str + f_pos, MAX_LINE_LEN - f_pos, "%d ", position[i]);
    }
    
    fputs(tmp_str, output_file);
    
    //printf("%s", tmp_str);

    fclose(input_file);
    fclose(output_file);
    return 0;
}

