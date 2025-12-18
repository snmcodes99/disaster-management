#ifndef UTILS_H
#define UTILS_H

// JSON building utilities
char* build_json_string(const char* format, ...);
char* escape_json_string(const char* str);

#endif