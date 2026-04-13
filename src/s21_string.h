#ifndef S21_STRING
#define S21_STRING

#include <stdarg.h>

typedef unsigned long long s21_size_t;

#define S21_NULL ((void *)0)

typedef struct {
  int minus;
  int plus;
  int space;
  int zero;
  int width;
  int precision;
  int length;
  char specifier;
} Flags;

void s21_itoa(int value, char *string);
void s21_utoa(unsigned long value, char *buffer);
const char *flags_parser(const char *format, Flags *flags);
const char *format_parser(const char *format, Flags *flags);
void apply_width_and_padding(char **out, const char *str, int len, Flags *flags,
                             int *written);
int process_d(char **out, va_list *args, Flags *flags);
int process_u(char **out, va_list *args, Flags *flags);
int process_s(char **out, va_list *args, Flags *flags);
int process_c(char **out, va_list *args, Flags *flags);
int process_f(char **out, va_list *args, Flags *flags);
char *handle_format(char *out, Flags *flags, va_list *args);
int s21_sprintf(char *string, const char *format, ...);

void *s21_memchr(const void *str, int c, s21_size_t n);
int s21_memcmp(const void *str1, const void *str2, s21_size_t n);
void *s21_memcpy(void *dest, const void *src, s21_size_t n);
void *s21_memset(void *str, int c, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strchr(const char *str, int c);
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);
char *s21_strncpy(char *dest, const char *src, s21_size_t n);
s21_size_t s21_strcspn(const char *str1, const char *str2);
char *s21_strerror(int errnum);
s21_size_t s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);

char *token_found_strtok(char *next, const char *delim);
char *s21_strtok(char *str, const char *delim);

void *s21_to_upper(const char *str);
void *s21_to_lower(const char *str);
void *s21_insert(const char *src, const char *str, s21_size_t start_index);
void *s21_trim(const char *src, const char *trim_chars);

#endif