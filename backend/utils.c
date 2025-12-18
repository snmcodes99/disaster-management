#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "utils.h"

char* build_json_string(const char* format, ...) {
    va_list args;
    va_start(args, format);
    
    int size = vsnprintf(NULL, 0, format, args);
    va_end(args);
    
    char* buffer = (char*)malloc(size + 1);
    
    va_start(args, format);
    vsnprintf(buffer, size + 1, format, args);
    va_end(args);
    
    return buffer;
}

char* escape_json_string(const char* str) {
    if (str == NULL) return strdup("");
    
    int len = strlen(str);
    char* escaped = (char*)malloc(len * 2 + 1);
    int j = 0;
    
    for (int i = 0; i < len; i++) {
        if (str[i] == '"' || str[i] == '\\') {
            escaped[j++] = '\\';
        }
        escaped[j++] = str[i];
    }
    escaped[j] = '\0';
    
    return escaped;
}