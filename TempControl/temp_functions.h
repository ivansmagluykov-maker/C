 /*
 * @file temp_functions.c
 * @author Smagluykov Ivan
 * @brief Файл содержит обьявление инструментов
 * @version 0.1.0
 * @date 27-12-2026
 * @see Проект "Курсовая работа основы Си".
 */


#define INPUT_FILE     "input.csv"        //<! Название файла с архивом
#define RAPPORT_FILE   "repport.txt"      //<! Сохранённый отчёт
#define CONFIG_BACKUP  "repport.old"      //<! Сохранённый отчёт старая версия

#define WHITE "\033[0m"
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[33m"
#define BLUE "\033[36m"

#pragma once
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "ctype.h"
#include "errno.h"
#include <windows.h>
#include <io.h>


/// @brief Массив со справочной информацией
extern const char *help_message;

/// @brief Структура опций запуска программ
typedef struct {
    const char *in_name;
    int out;
    int month;
} AppOptions;

extern AppOptions Options;

/// @brief структура метки времени
typedef struct {
    short YYYY;
    char MM;
    char DD;
    char hh;
    char mm;
} data;

/// @brief структура температур
typedef struct {
    short temp_max;
    short temp_min;
    float temp_ave;
} temp;

/// @brief структура отчёта
typedef struct {
    unsigned int correct_str;
    unsigned int uncorrect_str;
    data StartData;
    data StopData;
    data MaxTempData;
    data MinTempData;
    temp Temp;
} rapport;

/// @brief структура промежуточных расчётов средней температуры
typedef struct {
    long int calc_temp;
    long int calc_temp_y;
    unsigned long int calc;
    unsigned long int calc_Y;
} temp_date;

/// @brief структура распарсенной валидной строки
typedef struct {
    data Data;
    int Temp;
} stringData;

/// @brief массив структур хранения очёта
extern rapport rapport_year[13];

/// @brief массив структур промежуточных данных для расчёта средней темпернатуры
extern temp_date temp_date_year[13];

/// @brief Функция добавления цвета в консоль вывода
void enable_ansi_colors();

/// @brief Функция парсит строку в числ, возвращает "0" если неудачно.
/// @param str_value - Входная строка
/// @param out - выходное число
/// @return - "1" - успех, "0" ошибка
int parse_int(const char *str_value, int *out);

/// @brief Функция работы с входным файлом
/// @param argv - количество аргументов
/// @param argv[] - аргументы запуска
/// @param input_file - Входной файл.
/// @param opts - структура исполнения реализации
int FileControl_In(int argc, char *argv[], FILE **input_file, AppOptions *opts);

/// @brief Функция работы с выходным файлом
int FileControl_Out(FILE** outfile);

/// @brief Функция преобразования структуры данных в выходную строку.
/// @param outfile - указатель на выходной файл
/// @param outdata - массив символов подготовленный для вывода.
/// @param out_size - размер буфера outdata в байтах.
/// @param rapportData - структура данных необходимых для вывода.
/// @return Количество записанных символов (без '\0') "-1" при ошибке
int PrepRapport(FILE* outfile, unsigned int out_size, const rapport rapport_data[13], const AppOptions *opts);

/// @brief Функция обработки строки архива, формирование числовых данных
/// @param line - строка считанная из файла данных
/// @param stringData - структура данных текущей строки
/// @return "1" - если строка валидно "0"- если строка не строка.
int ParserData(const char *line, stringData *string_data);

/// @brief Функция обработки входных данных  (на лету)
/// @param stringData - структура данных текущей строки
/// @param temp_d - буфер
/// @param rapportData - структура данных необходимых для вывода.
void Analyzer_P(const stringData *string_data, temp_date *temp_d, rapport *rapport_data);

/// @brief Функция обработки входных данных  (на лету)
/// @param stringData - структура данных текущей строки
/// @param temp_d - буфер
/// @param rapportData - структура данных необходимых для вывода.
void Analyzer_Year(const stringData *string_data, temp_date temp_d[13], rapport rapport_data[13]);

/// @brief Функция реализации задержки консольного экрана с адоптацией для powershell
void p_console(void);