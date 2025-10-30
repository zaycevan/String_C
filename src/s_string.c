#include "s_string.h"

// Вычисляет длину строки str, не включая завершающий нулевой символ.
s_size_t s_strlen(const char* str) {
  s_size_t count = 0;

  while (*str != '\0') {
    str++;
    count++;
  }

  return count;
}

// Находит первое вхождение всей строки needle (не включая завершающий нулевой
// символ), которая появляется в строке haystack.
char* s_strstr(const char* haystack, const char* needle) {
  char* result = S_NULL;
  int flag_search = 0;

  if (*haystack == '\0' && *needle == '\0') {
    result = (char*)haystack;
  }

  while (*haystack != '\0' && flag_search == 0) {
    const char* temp_haystack = haystack;
    const char* temp_needle = needle;

    while (*temp_needle != '\0' && *temp_haystack == *temp_needle) {
      temp_haystack++;
      temp_needle++;
    }

    if (*temp_needle == '\0') {
      result = (char*)haystack;
      flag_search = 1;
    }

    haystack++;
  }

  return result;
}

//  Копирует до n символов из строки, на которую указывает src, в dest.
char* s_strncpy(char* dest, const char* src, s_size_t n) {
  char* result = dest;

  while (n > 0 && *src != '\0') {
    *dest = *src;
    n--;
    dest++;
    src++;
  }

  while (n > 0) {
    *dest = '\0';
    dest++;
    n--;
  }

  return result;
}

//  Находит первый символ в строке str1, который соответствует любому символу,
//  указанному в str2.
char* s_strpbrk(const char* str1, const char* str2) {
  const char* result = S_NULL;
  int flag_search = 0;

  while (*str1 != '\0' && flag_search == 0) {
    const char* temp_str2 = str2;

    while (*temp_str2 != '\0' && flag_search == 0) {
      if (*str1 == *temp_str2) {
        result = str1;
        flag_search = 1;
      } else {
        temp_str2++;
      }
    }

    str1++;
  }

  return (char*)result;
}

// Выполняет поиск последнего вхождения символа c (беззнаковый тип) в строке, на
// которую указывает аргумент str
char* s_strrchr(const char* str, int c) {
  const char* result = S_NULL;

  if (str != S_NULL) {
    while (*str != '\0') {
      if (*str == c) {
        result = str;
      }
      str++;
    }

    if (*str == c) {
      result = str;
    }
  }

  return (char*)result;
}

// Выполняет поиск первого вхождения символа c (беззнаковый тип) в строке, на
// которую указывает аргумент str.
char* s_strchr(const char* str, int c) {
  int is_match = 0;
  const char* ptr = str;
  if (str != S_NULL) {
    while (*ptr != '\0' && *ptr != c) {
      ptr++;
    }
    if (*ptr == c || c == '\0') {
      is_match = 1;
    }
  }

  return (is_match) ? (char*)ptr : S_NULL;
}

// Вычисляет длину начального сегмента str1, который полностью состоит из
// символов, не входящих в str2.
s_size_t s_strcspn(const char* string1, const char* string2) {
  int found = 0;
  s_size_t str1_len = s_strlen(string1);
  s_size_t str2_len = s_strlen(string2);
  s_size_t position = 0;

  while (!found && position < str1_len) {
    s_size_t j = 0;
    while (!found && j < str2_len) {
      if (string1[position] == string2[j]) {
        found = 1;
      } else {
        j++;
      }
    }

    if (!found) {
      position++;
    }
  }

  return position;
}

// Выполняет поиск первого вхождения символа c (беззнаковый тип) в первых n
// байтах строки, на которую указывает аргумент str.
void* s_memchr(const void* str, int c, s_size_t n) {
  const unsigned char* line = (const unsigned char*)str;
  unsigned char search_symbol = (unsigned char)c;
  void* result = S_NULL;

  if (str != S_NULL) {
    int flag = 0;
    for (s_size_t i = 0; i < n && !flag; i++) {
      if (line[i] == search_symbol && result == S_NULL) {
        result = (void*)(line + i);
        flag = 1;
      }
    }
  }
  return result;
}

// Сравнивает первые n байтов str1 и str2.
int s_memcmp(const void* s1, const void* s2, s_size_t n) {
  const unsigned char* p1 = (const unsigned char*)s1;
  const unsigned char* p2 = (const unsigned char*)s2;
  int result = 0;
  int flag = 0;

  for (s_size_t i = 0; i < n && !flag; i++) {
    if (p1[i] != p2[i]) {
      result = (int)(p1[i] - p2[i]);
      flag = 1;
    }
  }

  return result;
}

//  Копирует n символов из src в dest.
void* s_memcpy(void* dest, const void* src, s_size_t n) {
  unsigned char* line_copy = dest;
  const unsigned char* line_orig = src;

  for (s_size_t i = 0; i < n; i++) {
    line_copy[i] = line_orig[i];
  }

  return dest;
}

// Копирует символ c (беззнаковый тип) в первые n символов строки, на которую
// указывает  аргумент str.
void* s_memset(void* str, int c, s_size_t n) {
  unsigned char* line = str;
  unsigned char copy_symbol = (unsigned char)c;

  for (s_size_t i = 0; i < n; i++) {
    line[i] = copy_symbol;
  }

  return str;
}

//  Добавляет строку, на которую указывает src, в конец строки, на которую
//  указывает dest, длиной до n символов.
char* s_strncat(char* dest, const char* src, s_size_t n) {
  char* result = dest;

  while (*dest != '\0') {
    dest++;
  }

  while (n > 0 && *src != '\0') {
    *dest = *src;
    dest++;
    src++;
    n--;
  }

  *dest = '\0';

  return result;
}

// Сравнивает не более первых n байтов str1 и str2.
int s_strncmp(const char* str1, const char* str2, s_size_t n) {
  int result = 0;
  int flag = 0;

  while (!flag && n > 0 && result == 0) {
    unsigned char c1 = (unsigned char)*str1;
    unsigned char c2 = (unsigned char)*str2;

    if (c1 != c2) {
      result = (int)(c1 - c2);
    } else if (c1 == '\0') {
      flag = 1;
    }

    str1++;
    str2++;
    n--;
  }

  return result;
}

// Выполняет поиск во внутреннем массиве номера ошибки errnum и возвращает
// указатель на строку с сообщением об ошибке.
char* s_strerror(int errnum) {
  char* result = S_NULL;
  static char unknown[25];

  if ((errnum != 41) && (errnum != 58) &&
      (errnum >= 0 && errnum < ERRLISTSIZE)) {
    const char* error_array[] = ERROR_MESSAGES;
    // * по индексам 41 и 58 в массиве ошибок отстуствуют какие-либо ошибки
    result = (char*)error_array[errnum];
  } else {
    s_sprintf(unknown, "Unknown error %d", errnum);
    result = unknown;
  }

  return result;
}

// функция поиска разделителя в строке
static int delim_search(char** last_ptr, const char* delim, int is_start) {
  int flag = 0;
  int end_cycle = 1;
  while (**last_ptr != '\0' && end_cycle) {
    int is_delim = 0;
    for (const char* d = delim; *d != '\0' && !is_delim; d++) {
      if (**last_ptr == *d) {
        is_delim = 1;
      }
    }
    if ((is_start) ? (!is_delim) : (is_delim)) {
      end_cycle = 0;
    } else {
      (*last_ptr)++;
    }
  }
  flag = (**last_ptr == '\0') ? 1 : 0;
  return flag;
}

// Разбивает строку str на ряд токенов, разделенных delim.
char* s_strtok(char* str, const char* delim) {
  char* start_ptr = S_NULL;
  static char* last_ptr = S_NULL;
  if (str != S_NULL) {
    last_ptr = str;
  }
  if (last_ptr == S_NULL || *last_ptr == '\0') {
    start_ptr = S_NULL;
  } else {
    int is_start = 1;
    int flag = 0;
    flag = delim_search(&last_ptr, delim, is_start);

    start_ptr = (flag == 0) ? last_ptr : S_NULL;

    is_start = 0;
    delim_search(&last_ptr, delim, is_start);
    if (*last_ptr != '\0') {
      *last_ptr = '\0';
      last_ptr++;
    } else {
      last_ptr = S_NULL;
    }
  }

  return start_ptr;
}
