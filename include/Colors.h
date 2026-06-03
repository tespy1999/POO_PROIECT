#ifndef COLORS_H
#define COLORS_H

namespace Colors {
    // Culori standard
    const char* const RESET = "\033[0m";
    const char* const RED = "\033[31m";
    const char* const GREEN = "\033[32m";
    const char* const YELLOW = "\033[33m";
    const char* const BLUE = "\033[34m";
    const char* const MAGENTA = "\033[35m";
    const char* const CYAN = "\033[36m";
    const char* const WHITE = "\033[37m";
    const char* const BOLD = "\033[1m";

    // Culori specifice contextului pentru claritate
    const char* const MENU_HEADER = "\033[1;36m";    // Cyan Bold
    const char* const MENU_OPTION = "\033[1;33m";    // Galben Bold
    const char* const SUCCESS = "\033[1;32m";        // Verde Bold
    const char* const ERROR = "\033[1;31m";          // Rosu Bold
    const char* const WARNING = "\033[1;35m";        // Magenta Bold
    const char* const PRODUCT = "\033[1;37m";        // Alb Bold (produsele)
    const char* const INPUT = "\033[1;34m";          // Albastru Bold (intrare utilizator)
    const char* const INFO = "\033[1;36m";           // Cyan Bold (informatii)
}

#endif // COLORS_H
