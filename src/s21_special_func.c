#include <stdio.h>
#include <stdlib.h>

#include "s21_string.h"

void *s21_to_upper(const char *str) {
  char *res = S21_NULL;

  if (str != S21_NULL) {
    int len = 0;

    const char *ptr1 = str;
    while (*ptr1 != '\0') {
      len++;
      ptr1++;
    }

    res = (char *)malloc(len + 1);

    char *ptr = res;

    while (*str != '\0') {
      if (*str >= 'a' && *str <= 'z') {
        *ptr = *str - 32;
      } else {
        *ptr = *str;
      }

      ptr++;
      str++;
    }

    *ptr = '\0';
  }

  return res;
}

void *s21_to_lower(const char *str) {
  char *res = S21_NULL;

  if (str != S21_NULL) {
    int len = 0;

    const char *ptr1 = str;
    while (*ptr1 != '\0') {
      len++;
      ptr1++;
    }

    res = (char *)malloc(len + 1);

    char *ptr = res;

    while (*str != '\0') {
      if (*str >= 'A' && *str <= 'Z') {
        *ptr = *str + 32;
      } else {
        *ptr = *str;
      }

      ptr++;
      str++;
    }

    *ptr = '\0';
  }

  return res;
}

void *s21_insert(const char *src, const char *str, s21_size_t start_index) {
  void *res = S21_NULL;

  if (src != S21_NULL && str != S21_NULL) {
    s21_size_t src_len = s21_strlen(src);
    s21_size_t str_len = s21_strlen(str);

    if (start_index <= src_len) {
      res = (char *)malloc(src_len + str_len + 1);

      char *ptr_res = res;

      for (s21_size_t i = 0; i < start_index; i++) {
        *ptr_res = src[i];
        ptr_res++;
      }

      for (s21_size_t i = 0; i < str_len; i++) {
        *ptr_res = str[i];
        ptr_res++;
      }

      for (s21_size_t i = start_index; i < src_len; i++) {
        *ptr_res = src[i];
        ptr_res++;
      }

      *ptr_res = '\0';
    }
  }

  return res;
}

char *process_trim(char *res, const char *src, const char *trim_chars) {
  const char *start = src;

  while (*start != '\0' && s21_strchr(trim_chars, *start)) {
    start++;
  }

  if (*start == '\0') {
    res = (char *)malloc(1);
    *res = '\0';
  } else {
    const char *last = src + s21_strlen(src) - 1;

    while (last > start && s21_strchr(trim_chars, *last)) {
      last--;
    }

    s21_size_t res_len = last - start + 1;
    res = (char *)malloc(res_len + 1);
    char *res_ptr = res;
    while (start <= last) {
      *res_ptr = *start;
      res_ptr++;
      start++;
    }

    *res_ptr = '\0';
  }
  return res;
}

void *s21_trim(const char *src, const char *trim_chars) {
  char *res = S21_NULL;
  if (src != S21_NULL && trim_chars != S21_NULL) {
    if (*trim_chars == '\0') {
      s21_size_t src_len = s21_strlen(src);
      res = (char *)malloc(src_len + 1);
      for (s21_size_t i = 0; i < src_len; i++) {
        *(res + i) = src[i];
      }
      res[src_len] = '\0';
    } else {
      res = process_trim(res, src, trim_chars);
    }
  }
  return (void *)res;
}
