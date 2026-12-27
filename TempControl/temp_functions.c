
/**
 * @file temp_functions.c
 * @author Smagluykov Ivan
 * @brief Файл содержит реализацию инструментов
 * @version 0.1.0
 * @date 27-12-2026
 * @see Проект "Курсовая работа основы Си".
 */

#include "temp_functions.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdarg.h>
#include <errno.h>
#include <limits.h>
#include <windows.h>
#include <io.h>
#include <unistd.h>

const char *help_message =  "Commands: \r\n" 
"-h                     - Show this help message\r\n"
"-f <name>              - Specify input data file\r\n"
"-m <1-12>              - Select month for analysis (1 - January, ..., 12 - December)\r\n"
"-o                     - Save analysis report to \"rеpport.txt\" \r\n"
"End of commands\r\n";

temp_date temp_date_year[13] = {0};

rapport rapport_year[13] = {
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
                        {    .correct_str = 0,
                            .uncorrect_str = 0,
                            .Temp.temp_ave = 0,
                            .Temp.temp_max =  -32768,
                            .Temp.temp_min = 32767
                        },
};


void enable_ansi_colors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    SetConsoleMode(hOut, dwMode);
}

int FileControl_In(int argc, char *argv[], FILE **input_file, AppOptions *opts) {
    if (input_file == NULL || opts == NULL) {return 1;}
    
    opts->in_name  = NULL;
    opts->out      = 0;
    opts->month    = 0;

    int opt;
    opterr = 0;

    while ((opt = getopt(argc, argv, ":hf:m:o")) != -1) {


        switch (opt) {
            case 'h':
                printf("%s" WHITE, help_message);
                return -1;

            case 'f':
                opts->in_name = optarg;
                break;

            case 'm': {
                int m = 0;
                if (!parse_int(optarg, &m) || m < 1 || m > 12) {
                    printf(RED "Error: month must be a number between 1 and 12 (got: '%s')\n" WHITE, optarg);
                    return 1;
                }
                opts->month = m;
                break;
            }

            case 'o':
                opts->out = 1;
                break;

            case ':':
               printf(RED "Error: option '-%c' requires an argument.\n" WHITE, optopt);
                printf(RED "Error: unknown option '-%c'. Use %s -h for help.\n" WHITE, optopt, argv[0]);
                return 1;

            case '?':
            default:
                printf(RED "Error: unknown option '-%c'. Use %s -h for help.\n" WHITE, optopt, argv[0]);
                return 1;
        }
    }

    // Если передали лишние аргументы без ключа (например: TempAnaltic.exe file.csv)
    if (optind < argc) {
        printf(RED "Error: unexpected argument '%s'. Use -f <name> to specify a file.\n" WHITE, argv[optind]);
        return 1;
    }

    if (opts->in_name == NULL || opts->in_name[0] == '\0') {
        opts->in_name = INPUT_FILE;
    }

    *input_file = fopen(opts->in_name, "r");
    if (*input_file == NULL) {
        perror(RED "Error opening input file" WHITE);
        return 1;
    }

    return 0;
}


int FileControl_Out(FILE** outfile){
    
    if(Options.out == 0) return 0;

    FILE *check = fopen(RAPPORT_FILE, "r");
    
    if (check != NULL) {
        // Файл уже есть — закрываем и выходим, не трогаем его
        fclose(check);
        printf("Конфиг '%s' уже существует, пропускаем создание.\n", RAPPORT_FILE);
        remove(CONFIG_BACKUP);  // Игнорируем ошибку, если файла нет

        if (rename(RAPPORT_FILE, CONFIG_BACKUP) == 0) {
            printf("Старый конфиг сохранён как '%s'\n", CONFIG_BACKUP);
        } else {
            printf(RED "Ошибка: не удалось переименовать файл\n" WHITE);
            return 1;
        }
    }

    *outfile = fopen(RAPPORT_FILE, "w");
    if (outfile == NULL) {
        printf(RED "Ошибка: не удалось создать файл '%s'\n" WHITE, RAPPORT_FILE);
        return 1;
    }
    else{
        //Записываем в файл сведенья о кодировке UTF8
        //unsigned char bom[] = { 0xEF, 0xBB, 0xBF }; 
        //fwrite(bom, 1, sizeof(bom), cfg);
        return 0;
    }
}

/// @brief Функция парсит строку в числ, возвращает "0" если неудачно.
/// @param str_value - Входная строка
/// @param out - выходное число
/// @return - "1" - успех, "0" ошибка
int parse_int(const char *str_value, int *out) {
    if (str_value == NULL || out == NULL) {return 0;}
    
    char *end;
    errno = 0;

    long value = strtol(str_value, &end, 10);
    if (end == str_value || *end != '\0') {
        return 0;
    }
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return 0;
    }

    *out = (int)value;
    return 1;
}

/// @brief Функция преобразования структуры данных в выходную строку.
/// @param outdata - массив символов подготовленный для вывода.
/// @param rapportData - структура данных необходимых для вывода.
int PrepRapport(FILE* outfile, unsigned int out_size, const rapport rapport_data[13], const AppOptions *opts){
        if (outfile == NULL || rapport_data == NULL || out_size == 0) {
        return -1;
    }

    char outdata[out_size];
    char month[13][13] = {"All year", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};

    memset(outdata, 0, out_size);
    int written = 0;
    int select_m = opts->month;

    for(int i = select_m; i < 13; i++){
        
        if(rapport_data[i].correct_str == 0) {
            if (select_m == i && select_m != 0) break;
            continue;
        }

        written = snprintf(
            outdata, out_size,
            "Period %s:\n"
            "Valid lines processed: %u\n"
            "Analysis start: (%04u/%02u/%02u %02u:%02u)\n"
            "Analysis end: (%04u/%02u/%02u %02u:%02u)\n"
            "Max temperature for the period: (%04u/%02u/%02u %02u:%02u)  %d\n"
            "Min temperature for the period: (%04u/%02u/%02u %02u:%02u)  %d\n"
            "Average temperature for the period: %.2f \n\n",
            month[i], rapport_data[i].correct_str,
            rapport_data[i].StartData.YYYY,   rapport_data[i].StartData.MM, rapport_data[i].StartData.DD,
            rapport_data[i].StartData.hh,     rapport_data[i].StartData.mm,
            rapport_data[i].StopData.YYYY,    rapport_data[i].StopData.MM,  rapport_data[i].StopData.DD,
            rapport_data[i].StopData.hh,      rapport_data[i].StopData.mm,
            rapport_data[i].MaxTempData.YYYY, rapport_data[i].MaxTempData.MM, rapport_data[i].MaxTempData.DD,
            rapport_data[i].MaxTempData.hh,   rapport_data[i].MaxTempData.mm,
            rapport_data[i].Temp.temp_max,
            rapport_data[i].MinTempData.YYYY, rapport_data[i].MinTempData.MM, rapport_data[i].MinTempData.DD,
            rapport_data[i].MinTempData.hh,   rapport_data[i].MinTempData.mm,
            rapport_data[i].Temp.temp_min,
            rapport_data[i].Temp.temp_ave
        );
   
        if (written < 0 || (size_t)written >= out_size) {return -1;}
        
        if(opts->out == 1) fputs(outdata, outfile);
        else printf("%s", outdata);

        memset(outdata, 0, out_size);
        if (select_m == i && select_m != 0) break;
    }
    
    return written;
}

/// @brief Функция обработки строки архива, формирование числовых данных
/// @param line - строка считанная из файла данных
/// @param stringData - структура данных текущей строки
/// @return "1" - если строка валидно "0"- если строка не строка.
int  ParserData(const char *line, stringData *string_data){
    if (line == NULL || string_data == NULL) {return 0;}

    unsigned int year, month, day, hour, minute;
    int temp;
    char extra;

    int result = sscanf(line, "%u;%u;%u;%u;%u;%d %c",
                        &year, &month, &day, &hour, &minute, &temp, &extra);

    if (result != 6) return 0;
    if (year == 0) return 0;
    if (month == 0 || month > 12) return 0;
    if (day == 0 || day > 31) return 0;
    if (hour > 23) return 0;
    if (minute > 59) return 0;
    if (temp < -274) return 0;
    if (temp > 1000000) return 0;

    string_data->Data.YYYY = year;
    string_data->Data.MM   = month;
    string_data->Data.DD   = day;
    string_data->Data.hh   = hour;
    string_data->Data.mm   = minute;
    string_data->Temp      = temp;
    
    return 1;
}

/// @brief Функция обработки входных данных (на лету) формирование выходной структуры
/// @param stringData - структура данных текущей строки
/// @param rapportData - структура данных необходимых для вывода.
/// @param temp_d - промежуточная структура
void Analyzer_P(const stringData *string_data, temp_date *temp_d, rapport *rapport_data){
    
    if(string_data->Temp > rapport_data->Temp.temp_max) {
        rapport_data->Temp.temp_max = string_data->Temp;
        rapport_data->MaxTempData = string_data->Data;
    }
    
    if(string_data->Temp < rapport_data->Temp.temp_min) {
        rapport_data->Temp.temp_min = string_data->Temp;
        rapport_data->MinTempData = string_data->Data;
    }
    
    if(temp_d->calc == 0){
        rapport_data->StartData = string_data->Data;
    }
    else rapport_data->StopData = string_data->Data;
    
    temp_d->calc_temp += string_data->Temp;
    temp_d->calc++;

    if(temp_d->calc != 0) rapport_data->Temp.temp_ave = (float)temp_d->calc_temp / temp_d->calc;
}

/// @brief Функция обработки входных данных (на лету) формирование выходной структуры
/// @param stringData - структура данных текущей строки
/// @param rapportData - структура данных необходимых для вывода.
/// @param temp_d - промежуточная структура
void Analyzer_Year(const stringData *string_data, temp_date temp_d[13], rapport rapport_data[13]){
    
    unsigned int month = (unsigned int)(string_data->Data.MM);
    if(month > 13) return;

    if(string_data->Temp > rapport_data[0].Temp.temp_max) {
        rapport_data[0].Temp.temp_max = string_data->Temp;
        rapport_data[0].MaxTempData = string_data->Data;
    }
    
    if(string_data->Temp < rapport_data[0].Temp.temp_min) {
        rapport_data[0].Temp.temp_min = string_data->Temp;
        rapport_data[0].MinTempData = string_data->Data;
    }

    if(string_data->Temp > rapport_data[month].Temp.temp_max) {
        rapport_data[month].Temp.temp_max = string_data->Temp;
        rapport_data[month].MaxTempData = string_data->Data;
    }
    
    if(string_data->Temp < rapport_data[month].Temp.temp_min) {
        rapport_data[month].Temp.temp_min = string_data->Temp;
        rapport_data[month].MinTempData = string_data->Data;
    }
    
    if(temp_d[0].calc == 0){
        rapport_data[0].StartData = string_data->Data;
        rapport_data[0].StopData = string_data->Data;
    }
    else rapport_data[0].StopData = string_data->Data;

    if(temp_d[month].calc == 0){
        rapport_data[month].StartData = string_data->Data;
        rapport_data[month].StopData = string_data->Data;
    }
    else rapport_data[month].StopData = string_data->Data;

    
    temp_d[0].calc_temp += string_data->Temp;
    temp_d[0].calc++;
    
    temp_d[month].calc_temp += string_data->Temp;
    temp_d[month].calc++;
    
    rapport_data[0].correct_str += 1;
    rapport_data[month].correct_str += 1;

    if(temp_d[0].calc != 0) rapport_data[0].Temp.temp_ave = (float)temp_d[0].calc_temp / temp_d[0].calc;
    if(temp_d[month].calc != 0) rapport_data[month].Temp.temp_ave = (float)temp_d[month].calc_temp / temp_d[month].calc;
}

void p_console(void) {
    DWORD ID[2];
    if (GetConsoleProcessList(ID, 2) == 1) {
        printf("\nPress Enter to exit...");
        fflush(stdout);
        getchar();
    }
}