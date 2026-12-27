
/**
 * @file file_t.c
 * @author Smagluykov Ivan
 * @brief Файл содержит обьявление инструментов работы с файлами
 * @version 0.1.0
 * @date 27-12-2026
 * @see Проект "Курсовая работа основы Си".
 */

#pragma once

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "ctype.h"
#include "errno.h"
#include <windows.h>
#include <io.h>




void enable_ansi_colors();

/// @brief Функция работы с входным файлом
/// @param outdata - массив символов подготовленный для вывода.
/// @param rapportData - структура данных необходимых для вывода.
/// @warning  требует реализации.
int FileControl_In(int argc, char *argv[], FILE** input_file);

/// @brief Функция работы с выходным файлом
int FileControl_Out(FILE** outfile);
