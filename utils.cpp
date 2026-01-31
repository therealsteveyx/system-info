#include "utils.h"

HANDLE hConsole;

void Color(int c) {
    SetConsoleTextAttribute(hConsole, c);
}

void Header() {
    Color(11);
    std::cout << R"(
   ╔═══════════════════════════════════════════════════════╗
   ║               S Y S T E M   I N F O                   ║
   ╚═══════════════════════════════════════════════════════╝
)" << std::endl;
}

void Section(const char* title) {
    Color(14);
    std::cout << "   [" << title << "]\n";
    Color(8);
    std::cout << "   ───────────────────────────────────────────────────\n";
}

void Info(const char* label, const std::string& value) {
    Color(8);
    std::cout << "   " << std::left << std::setw(20) << label;
    Color(15);
    std::cout << value << "\n";
}

void Status(const char* label, bool on) {
    Color(8);
    std::cout << "   " << std::left << std::setw(20) << label;
    Color(on ? 10 : 12);
    std::cout << (on ? "ENABLED" : "DISABLED") << "\n";
}
