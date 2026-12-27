
/**
 * @file tempfun.h
 * @author Smagluykov Ivan
 * @brief Файл содержит реализацию инструментов по проекту
 * @version 0.1.0
 * @date 01-12-2026
 * @see Проект "Генератор влажности".
 */

#pragma once

#include <stdio.h>


//! Массив со справочной информацией
extern const char *help_message;

typedef struct {
    short YYYY;
    char MM;
    char DD;
    char hh;
    char mm;
} data;

typedef struct {
    short temp_max; // = -32767;
    short temp_min; // = 32768;
    float temp_ave;
} temp;

typedef struct {
    unsigned int correct_str;
    unsigned int uncorrect_str;
    data StartData;
    data StopData;
    data MaxTempData;
    data MinTempData;
    temp Temp;
} rapport;



typedef struct {
    long int calc_temp;
    long int calc_temp_y;
    unsigned long int calc;
    unsigned long int calc_Y;
} temp_date;

typedef struct {
    data Data;
    int Temp;
} stringData;

extern rapport rapport_year[13];

extern temp_date temp_date_year[13];

/// @brief Функция преобразования структуры данных в выходную строку.
/// @param outdata - массив символов подготовленный для вывода.
/// @param out_size - размер буфера outdata в байтах.
/// @param rapportData - структура данных необходимых для вывода.
/// @return Количество записанных символов (без '\0') "-1" при ошибке
int PrepRapport(FILE* outfile, unsigned int out_size, const rapport rapport_data[13]);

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