#pragma once
#include <windows.h>
#include <iostream>
#include <string>
#include <iomanip>

extern HANDLE hConsole;

void Color(int c);
void Header();
void Section(const char* title);
void Info(const char* label, const std::string& value);
void Status(const char* label, bool on);
