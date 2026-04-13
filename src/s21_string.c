#include "s21_string.h"

#include "s21_strerror.h"

void *s21_memchr(const void *str, int c, s21_size_t n) {
  const unsigned char *ptr = (const unsigned char *)str;
  unsigned char ch = (unsigned char)c;

  void *result = S21_NULL;

  for (s21_size_t i = 0; i < n; i++) {
    if (*(ptr + i) == ch) {
      result = (void *)(ptr + i);
      break;
    }
  }

  return result;
}

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  const unsigned char *ptr1 = (const unsigned char *)str1;
  const unsigned char *ptr2 = (const unsigned char *)str2;

  int return_count = 0;

  for (s21_size_t i = 0; i < n; i++) {
    if (ptr1[i] != ptr2[i]) {
      return_count = ptr1[i] - ptr2[i];
      break;
    }
  }

  return return_count;
}

void *s21_memcpy(void *dest, const void *src, s21_size_t n) {
  unsigned char *d = (unsigned char *)dest;
  const unsigned char *s = (const unsigned char *)src;

  for (s21_size_t i = 0; i < n; i++) {
    d[i] = s[i];
  }

  return dest;
}

void *s21_memset(void *str, int c, s21_size_t n) {
  unsigned char *s = (unsigned char *)str;
  unsigned char ch = (unsigned char)c;

  for (s21_size_t i = 0; i < n; i++) {
    s[i] = ch;
  }

  return str;
}

char *s21_strncat(char *dest, const char *src, s21_size_t n) {
  char *ptr = dest;

  while (*ptr != '\0') {
    ptr++;
  }

  s21_size_t i = 0;
  while (i < n && *(src + i) != '\0') {
    *(ptr + i) = *(src + i);
    i++;
  }

  *(ptr + i) = '\0';

  return dest;
}

char *s21_strchr(const char *str, int c) {
  unsigned char ch = (unsigned char)c;
  unsigned char *ptr = (unsigned char *)str;

  void *res = S21_NULL;

  int flag = 1;

  while (*ptr != '\0' && flag) {
    if ((unsigned char)*ptr == ch) {
      res = (char *)ptr;
      flag = 0;
    }

    ptr++;
  }

  if (ch == '\0') {
    res = (char *)ptr;
  }

  return res;
}

int s21_strncmp(const char *str1, const char *str2, s21_size_t n) {
  int res = 0;
  s21_size_t counter = 0;

  while (counter < n && res == 0) {
    if (str1[counter] != str2[counter]) {
      res = (unsigned char)str1[counter] - (unsigned char)str2[counter];
    }
    if (str1[counter] == '\0') {
      break;
    }
    counter++;
  }

  return res;
}

char *s21_strncpy(char *dest, const char *src, s21_size_t n) {
  char *ptr = dest;
  s21_size_t counter = 0;

  while (counter < n && src[counter] != '\0') {
    ptr[counter] = src[counter];
    counter++;
  }

  while (counter < n) {
    ptr[counter] = '\0';
    counter++;
  }

  return dest;
}

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  s21_size_t count = 0;
  int found = 0;

  while (str1[count] != '\0' && !found) {
    int i = 0;

    while (str2[i] != '\0') {
      if (str1[count] == str2[i]) {
        found = 1;
        break;
      }
      i++;
    }

    if (!found) {
      count++;
    }
  }

  return count;
}

s21_size_t s21_strlen(const char *str) {
  s21_size_t len = 0;

  while (str[len] != '\0') {
    len++;
  }

  return len;
}

char *s21_strpbrk(const char *str1, const char *str2) {
  char *res = S21_NULL;
  const char *ptr1 = str1;

  while (*ptr1 != '\0' && res == S21_NULL) {
    int i = 0;

    while (str2[i] != '\0') {
      if (*ptr1 == str2[i]) {
        res = (char *)ptr1;
      }

      i++;
    }

    ptr1++;
  }

  return res;
}

char *s21_strrchr(const char *str, int c) {
  char *last_ch = S21_NULL;
  int i = 0;

  while (str[i] != '\0') {
    if ((unsigned char)str[i] == (unsigned char)c) {
      last_ch = (char *)(str + i);
    }
    i++;
  }

  if ((unsigned char)c == '\0') {
    last_ch = (char *)(str + i);
  }

  return last_ch;
}

char *s21_strstr(const char *haystack, const char *needle) {
  unsigned char *ptr = (unsigned char *)haystack;
  // char* ptr = (char*)haystack;
  char *res = S21_NULL;

  if (*needle == '\0') {
    res = (char *)haystack;
  }

  int i = 0;
  int match = 0;

  while (*ptr != '\0' && !match) {
    i = 0;
    match = 1;

    while (needle[i] != '\0' && match) {
      if (ptr[i] == '\0' || ptr[i] != needle[i]) {
        match = 0;
      }
      i++;
    }
    if (match) {
      res = (char *)(ptr);
    }
    ptr++;
  }

  return res;
}

char *token_found_strtok(char *next, const char *delim) {
  while (*next != '\0') {
    const char *d = delim;
    int is_delim = 0;
    while (*d != '\0') {
      if (*next == *d) {
        is_delim = 1;
        break;
      }
      d++;
    }
    if (is_delim) {
      *next = '\0';
      next++;
      break;
    }
    next++;
  }

  return next;
}
char *s21_strtok(char *str, const char *delim) {
  static char *next = S21_NULL;
  char *token_start = S21_NULL;
  int token_found = 0;
  if (str != S21_NULL) {
    next = str;
  }
  while (next != S21_NULL && *next != '\0' && !token_found) {
    const char *d = delim;
    int is_delim = 0;

    while (*d != '\0') {
      if (*next == *d) {
        is_delim = 1;
        break;
      }
      d++;
    }
    if (!is_delim) {
      token_start = next;
      token_found = 1;
    } else {
      next++;
    }
  }
  if (token_found) {
    next = token_found_strtok(next, delim);
  }

  if (token_start != S21_NULL && *token_start == '\0') {
    token_start = S21_NULL;
  }
  return token_start;
}

char *s21_strerror(int errnum) {
  static const char *error_messages[] = ERROR_MESSAGES;

  char *res = S21_NULL;
  if (errnum < 0 || errnum > max_error || error_messages[errnum] == S21_NULL) {
    res = "Unknown error";
  } else {
    res = (char *)error_messages[errnum];
  }

  return res;
}