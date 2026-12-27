/**
 * @file temp_functions.c
 * @author Smagluykov Ivan
 * @brief Файл содержит реализацию инструментов
 * @version 0.1.0
 * @date 27-12-2026
 * @see Проект "Курсовая работа основы Си".
 */

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "ctype.h"
#include "errno.h"
#include <windows.h>
#include <io.h>
#include "temp_functions.h"

#define MAX_LINE_LEN    100         //<! Максимальная длина считываемой строки
#define OUT_LINE    2048            //<! Максимальная длина строки отчёта

AppOptions Options = {.in_name = NULL, .month = 0, .out = 0};

temp d_temp = {.temp_max = -32768, .temp_min = 32767, .temp_ave = 0};

stringData string_data;

int main(int argc, char *argv[]) {
    
    SetConsoleOutputCP(65001);
    enable_ansi_colors();

    FILE *input_file = NULL;
    FILE *outFile = NULL;
    
    if(FileControl_In(argc, argv, &input_file,  &Options)) return 1;

    if(FileControl_Out(&outFile)) {
        fclose(input_file);
        return 1;
    }
    
    
       
    char line[MAX_LINE_LEN];
    char out_str[2048];
    unsigned int str_num = 0;
    
    while (fgets(line, sizeof(line), input_file)) {
        if(ParserData(line, &string_data) == 0) {
            //Если строка испорченная то выводим и пропусаем
            printf("Invalid string [%d] %s", str_num, line);
            snprintf(out_str, OUT_LINE, "Invalid string [%d] %s", str_num, line);
            if(Options.out == 1) fputs(out_str, outFile);
            str_num++;
            continue;
        }
        //Анализируем правильные строки
        Analyzer_Year(&string_data, temp_date_year, rapport_year);
        str_num++;
    }
    //Формируем отчёт
    PrepRapport(outFile, OUT_LINE, rapport_year, &Options);
    if(Options.out == 1) printf("Report saved to repport.txt\n");
    fclose(input_file);
    if(Options.out == 1) fclose(outFile);
    //всем спасибо, нажмите эникей
    p_console();
    return 0;
}

