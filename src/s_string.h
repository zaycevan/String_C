#ifndef S_STRING
#define S_STRING

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include <stdio.h>
#include <stdlib.h>

#include "strerrorLib.h"

#define S_NULL ((void*)0)

typedef unsigned long int s_size_t;

int s_strncmp(const char* str1, const char* str2, s_size_t n);
char* s_strncat(char* dest, const char* src, s_size_t n);
void* s_memset(void* str, int c, s_size_t n);
void* s_memcpy(void* dest, const void* src, s_size_t n);
int s_memcmp(const void* s1, const void* s2, s_size_t n);
void* s_memchr(const void* str, int c, s_size_t n);
char* s_strerror(int errnum);
char* s_strpbrk(const char* str1, const char* str2);
char* s_strrchr(const char* str, int c);
char* s_strstr(const char* haystack, const char* needle);
s_size_t s_strlen(const char* str);
char* s_strncpy(char* dest, const char* src, s_size_t n);
char* s_strchr(const char* str, int c);
s_size_t s_strcspn(const char* string1, const char* string2);
char* s_strtok(char* str, const char* delim);

#endif