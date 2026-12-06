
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
#define MAX_WORD   101        // Максимальная длина считываемой строки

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
    
    if (fseek(input_file, 0, SEEK_SET) != 0) {
        printf(RED "Файл '%s' пустой \n" WHITE, input_name);
        fclose(input_file);
        fclose(output_file);
        return 1;
    }
    

    char line[MAX_LINE_LEN] ;
    char word_1[MAX_WORD];
    char word_2[MAX_WORD];
    char temp_str[MAX_WORD];
    char out_str[MAX_WORD];


    memset(word_1, 0, MAX_WORD);
    memset(word_2, 0, MAX_WORD);
    memset(temp_str, 0, MAX_WORD);
    memset(out_str, 0, MAX_WORD);
    
    fgets(line, sizeof(line), input_file);
    
    //if (sscanf(line, "%99s %99s", word_1, word_2) == 2) {
        
    char *token = strtok(line, " "); // Вернет "яблоко";
    //printf(YELLOW "word_1 = %s - %d \n" WHITE, token, strlen(token));
    sscanf(token, "%100s", word_1);
    token = strtok(NULL, " ");
    //printf(YELLOW "word_1 = %s - %d \n" WHITE, token, strlen(token));
    sscanf(token, "%100s", word_2);

   
        
    const int i = strlen(word_1);
    const int j = strlen(word_2);
        
    //printf(YELLOW "word_1 = %s - %d \n" WHITE, word_1, i);
    //printf(YELLOW "word_2 = %s - %d \n" WHITE, word_2, j);
    
    int n = 0;
    
    for (char s_char = 'a'; s_char <= 'z'; s_char++){
        int a_count = 0;
        int b_count = 0;
        for(int a = 0; a < i; a++){
            if(word_1[a] == s_char) a_count++;
        }
        for(int b = 0; b < j; b++){
            if(word_2[b] == s_char) b_count++;
        }

        if(a_count == 1 && b_count == 1) {
            //printf(GREEN "%c word-1 = %d word-2 = %d \n" WHITE, s_char, a_count, b_count);
            temp_str[n] = s_char;
            n++;
        }
        
    }

    for(int f = 0; f < n; f++) {
        int len = strlen(out_str);
        if (len != 0) {
            out_str[len] = ' ';
            out_str[len + 1] = temp_str[f];
        }
        else out_str[len] = temp_str[f];
            
    }
    
    
    
    printf(RED "%s" WHITE, out_str);
    fputs(out_str, output_file);
    
    

    fclose(input_file);
    fclose(output_file);
    return 0;
}

