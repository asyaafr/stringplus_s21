#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_string.h"

// ТЕСТЫs21_strlen
START_TEST(test_strlen_1) {
  ck_assert_int_eq(s21_strlen("Hello"), strlen("Hello"));
}
END_TEST

START_TEST(test_strlen_2) { ck_assert_int_eq(s21_strlen(""), strlen("")); }
END_TEST

START_TEST(test_strlen_3) { ck_assert_int_eq(s21_strlen("A"), strlen("A")); }
END_TEST

START_TEST(test_strlen_4) {
  ck_assert_int_eq(s21_strlen("1234567890"), strlen("1234567890"));
}
END_TEST

START_TEST(test_strlen_5) {
  ck_assert_int_eq(
      s21_strlen("Hello, World! This is a very long string for testing."),
      strlen("Hello, World! This is a very long string for testing."));
}
END_TEST

START_TEST(test_strlen_6) {
  ck_assert_int_eq(s21_strlen("Line1\nLine2\nLine3"),
                   strlen("Line1\nLine2\nLine3"));
}
END_TEST

// ТЕСТЫs21_memchr
START_TEST(test_memchr_1) {
  const char str[] = "Hello, World!";
  ck_assert_ptr_eq(s21_memchr(str, 'W', 13), memchr(str, 'W', 13));
}
END_TEST

START_TEST(test_memchr_2) {
  const char str[] = "Hello, World!";
  ck_assert_ptr_eq(s21_memchr(str, 'Z', 13), memchr(str, 'Z', 13));
}
END_TEST

START_TEST(test_memchr_3) {
  const char str[] = "Hello";
  ck_assert_ptr_eq(s21_memchr(str, 'H', 5), memchr(str, 'H', 5));
}
END_TEST

START_TEST(test_memchr_4) {
  const char str[] = "Test\0String";
  ck_assert_ptr_eq(s21_memchr(str, '\0', 11), memchr(str, '\0', 11));
}
END_TEST

START_TEST(test_memchr_5) {
  const char str[] = "abcdefgh";
  ck_assert_ptr_eq(s21_memchr(str, 'h', 8), memchr(str, 'h', 8));
}
END_TEST

START_TEST(test_memchr_6) {
  const char str[] = "12345";
  ck_assert_ptr_eq(s21_memchr(str, '3', 5), memchr(str, '3', 5));
}
END_TEST

// ТЕСТЫs21_memcmp
START_TEST(test_memcmp_1) {
  ck_assert_int_eq(s21_memcmp("Hello", "Hello", 5),
                   memcmp("Hello", "Hello", 5));
}
END_TEST

START_TEST(test_memcmp_2) {
  const char s1[] = "Hello";
  const char s2[] = "World";
  ck_assert_int_eq(s21_memcmp(s1, s2, 5) < 0, memcmp(s1, s2, 5) < 0);
}
END_TEST

START_TEST(test_memcmp_3) {
  const char s1[] = "World";
  const char s2[] = "Hello";
  ck_assert_int_eq(s21_memcmp(s1, s2, 5) > 0, memcmp(s1, s2, 5) > 0);
}
END_TEST

START_TEST(test_memcmp_4) {
  ck_assert_int_eq(s21_memcmp("abc", "xyz", 0), memcmp("abc", "xyz", 0));
}
END_TEST

START_TEST(test_memcmp_5) {
  ck_assert_int_eq(s21_memcmp("Test", "Test", 4), memcmp("Test", "Test", 4));
}
END_TEST

START_TEST(test_memcmp_6) {
  ck_assert_int_eq(s21_memcmp("abcd", "abce", 3), memcmp("abcd", "abce", 3));
}
END_TEST

// ТЕСТЫs21_memcpy
START_TEST(test_memcpy_1) {
  char src[] = "Hello";
  char dest1[10] = {0};
  char dest2[10] = {0};
  s21_memcpy(dest1, src, 6);
  memcpy(dest2, src, 6);
  ck_assert_mem_eq(dest1, dest2, 10);
}
END_TEST

START_TEST(test_memcpy_2) {
  char src[] = "1234567890";
  char dest1[20] = {0};
  char dest2[20] = {0};
  s21_memcpy(dest1, src, 11);
  memcpy(dest2, src, 11);
  ck_assert_mem_eq(dest1, dest2, 20);
}
END_TEST

START_TEST(test_memcpy_3) {
  char src[] = "Test";
  char dest1[10] = {0};
  char dest2[10] = {0};
  s21_memcpy(dest1, src, 4);
  memcpy(dest2, src, 4);
  ck_assert_mem_eq(dest1, dest2, 10);
}
END_TEST

START_TEST(test_memcpy_4) {
  char src[] = "A";
  char dest1[5] = {0};
  char dest2[5] = {0};
  s21_memcpy(dest1, src, 1);
  memcpy(dest2, src, 1);
  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

START_TEST(test_memcpy_5) {
  int src[] = {1, 2, 3, 4, 5};
  int dest1[5] = {0};
  int dest2[5] = {0};
  s21_memcpy(dest1, src, sizeof(int) * 5);
  memcpy(dest2, src, sizeof(int) * 5);
  ck_assert_mem_eq(dest1, dest2, sizeof(int) * 5);
}
END_TEST

START_TEST(test_memcpy_6) {
  char src[] = "";
  char dest1[5] = "xxxx";
  char dest2[5] = "xxxx";
  s21_memcpy(dest1, src, 1);
  memcpy(dest2, src, 1);
  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

// ТЕСТЫs21_memset
START_TEST(test_memset_1) {
  char str1[20] = "Hello, World!";
  char str2[20] = "Hello, World!";
  s21_memset(str1, 'X', 5);
  memset(str2, 'X', 5);
  ck_assert_mem_eq(str1, str2, 20);
}
END_TEST

START_TEST(test_memset_2) {
  char str1[10] = {0};
  char str2[10] = {0};
  s21_memset(str1, 'A', 10);
  memset(str2, 'A', 10);
  ck_assert_mem_eq(str1, str2, 10);
}
END_TEST

START_TEST(test_memset_3) {
  char str1[15] = "Test string";
  char str2[15] = "Test string";
  s21_memset(str1, 0, 15);
  memset(str2, 0, 15);
  ck_assert_mem_eq(str1, str2, 15);
}
END_TEST

START_TEST(test_memset_4) {
  int arr1[5] = {1, 2, 3, 4, 5};
  int arr2[5] = {1, 2, 3, 4, 5};
  s21_memset(arr1, 0, sizeof(int) * 5);
  memset(arr2, 0, sizeof(int) * 5);
  ck_assert_mem_eq(arr1, arr2, sizeof(int) * 5);
}
END_TEST

START_TEST(test_memset_5) {
  char str1[5] = "AAAA";
  char str2[5] = "AAAA";
  s21_memset(str1, 'B', 2);
  memset(str2, 'B', 2);
  ck_assert_mem_eq(str1, str2, 5);
}
END_TEST

START_TEST(test_memset_6) {
  char str1[100];
  char str2[100];
  s21_memset(str1, '*', 100);
  memset(str2, '*', 100);
  ck_assert_mem_eq(str1, str2, 100);
}
END_TEST

// ТЕСТЫs21_strchr
START_TEST(test_strchr_1) {
  const char str[] = "Hello, World!";
  ck_assert_ptr_eq(s21_strchr(str, 'W'), strchr(str, 'W'));
}
END_TEST

START_TEST(test_strchr_2) {
  const char str[] = "Hello";
  ck_assert_ptr_eq(s21_strchr(str, 'Z'), strchr(str, 'Z'));
}
END_TEST

START_TEST(test_strchr_3) {
  const char str[] = "Test";
  ck_assert_ptr_eq(s21_strchr(str, '\0'), strchr(str, '\0'));
}
END_TEST

START_TEST(test_strchr_4) {
  const char str[] = "abcdef";
  ck_assert_ptr_eq(s21_strchr(str, 'a'), strchr(str, 'a'));
}
END_TEST

START_TEST(test_strchr_5) {
  const char str[] = "12345";
  ck_assert_ptr_eq(s21_strchr(str, '5'), strchr(str, '5'));
}
END_TEST

START_TEST(test_strchr_6) {
  const char str[] = "String with spaces";
  ck_assert_ptr_eq(s21_strchr(str, ' '), strchr(str, ' '));
}
END_TEST

// ТЕСТЫs21_strncmp
START_TEST(test_strncmp_1) {
  ck_assert_int_eq(s21_strncmp("Hello", "Hello", 5),
                   strncmp("Hello", "Hello", 5));
}
END_TEST

START_TEST(test_strncmp_2) {
  const char s1[] = "Hello";
  const char s2[] = "Help";
  ck_assert_int_eq(s21_strncmp(s1, s2, 3), strncmp(s1, s2, 3));
}
END_TEST

START_TEST(test_strncmp_3) {
  const char s1[] = "abc";
  const char s2[] = "xyz";
  ck_assert_int_eq(s21_strncmp(s1, s2, 3) < 0, strncmp(s1, s2, 3) < 0);
}
END_TEST

START_TEST(test_strncmp_4) {
  ck_assert_int_eq(s21_strncmp("", "", 1), strncmp("", "", 1));
}
END_TEST

START_TEST(test_strncmp_5) {
  ck_assert_int_eq(s21_strncmp("Test", "Test", 10),
                   strncmp("Test", "Test", 10));
}
END_TEST

START_TEST(test_strncmp_6) {
  const char s1[] = "zzz";
  const char s2[] = "aaa";
  ck_assert_int_eq(s21_strncmp(s1, s2, 3) > 0, strncmp(s1, s2, 3) > 0);
}
END_TEST

// ТЕСТЫs21_strncpy
START_TEST(test_strncpy_1) {
  char src[] = "Hello";
  char dest1[10] = {0};
  char dest2[10] = {0};
  s21_strncpy(dest1, src, 10);
  strncpy(dest2, src, 10);
  ck_assert_mem_eq(dest1, dest2, 10);
}
END_TEST

START_TEST(test_strncpy_2) {
  char src[] = "Test";
  char dest1[10] = {0};
  char dest2[10] = {0};
  s21_strncpy(dest1, src, 4);
  strncpy(dest2, src, 4);
  ck_assert_mem_eq(dest1, dest2, 10);
}
END_TEST

START_TEST(test_strncpy_3) {
  char src[] = "Short";
  char dest1[20] = {0};
  char dest2[20] = {0};
  s21_strncpy(dest1, src, 20);
  strncpy(dest2, src, 20);
  ck_assert_mem_eq(dest1, dest2, 20);
}
END_TEST

START_TEST(test_strncpy_4) {
  char src[] = "Copy me!";
  char dest1[5];
  char dest2[5];
  s21_strncpy(dest1, src, 5);
  strncpy(dest2, src, 5);
  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

START_TEST(test_strncpy_5) {
  char src[] = "";
  char dest1[10] = "xxxxxxxxx";
  char dest2[10] = "xxxxxxxxx";
  s21_strncpy(dest1, src, 5);
  strncpy(dest2, src, 5);
  ck_assert_mem_eq(dest1, dest2, 10);
}
END_TEST

START_TEST(test_strncpy_6) {
  char src[] = "1234567890";
  char dest1[6];
  char dest2[6];
  s21_strncpy(dest1, src, 5);
  strncpy(dest2, src, 5);
  ck_assert_mem_eq(dest1, dest2, 5);
}
END_TEST

// ТЕСТЫs21_strncat
START_TEST(test_strncat_1) {
  char dest1[20] = "Hello";
  char dest2[20] = "Hello";
  s21_strncat(dest1, " World", 7);
  strncat(dest2, " World", 7);
  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strncat_2) {
  char dest1[20] = "Test";
  char dest2[20] = "Test";
  s21_strncat(dest1, "123", 2);
  strncat(dest2, "123", 2);
  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strncat_3) {
  char dest1[30] = "Start";
  char dest2[30] = "Start";
  s21_strncat(dest1, "", 5);
  strncat(dest2, "", 5);
  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strncat_4) {
  char dest1[20] = "";
  char dest2[20] = "";
  s21_strncat(dest1, "First", 6);
  strncat(dest2, "First", 6);
  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strncat_5) {
  char dest1[50] = "ABC";
  char dest2[50] = "ABC";
  s21_strncat(dest1, "DEFGHIJKLMNOP", 10);
  strncat(dest2, "DEFGHIJKLMNOP", 10);
  ck_assert_str_eq(dest1, dest2);
}
END_TEST

START_TEST(test_strncat_6) {
  char dest1[20] = "One";
  char dest2[20] = "One";
  s21_strncat(dest1, "Two", 0);
  strncat(dest2, "Two", 0);
  ck_assert_str_eq(dest1, dest2);
}
END_TEST

// ТЕСТЫs21_strcspn
START_TEST(test_strcspn_1) {
  ck_assert_int_eq(s21_strcspn("Hello, World!", "aeiou"),
                   strcspn("Hello, World!", "aeiou"));
}
END_TEST

START_TEST(test_strcspn_2) {
  ck_assert_int_eq(s21_strcspn("bcdfg", "aeiou"), strcspn("bcdfg", "aeiou"));
}
END_TEST

START_TEST(test_strcspn_3) {
  ck_assert_int_eq(s21_strcspn("Test", ""), strcspn("Test", ""));
}
END_TEST

START_TEST(test_strcspn_4) {
  ck_assert_int_eq(s21_strcspn("Hello", "H"), strcspn("Hello", "H"));
}
END_TEST

START_TEST(test_strcspn_5) {
  ck_assert_int_eq(s21_strcspn("12345", "9"), strcspn("12345", "9"));
}
END_TEST

START_TEST(test_strcspn_6) {
  ck_assert_int_eq(s21_strcspn("abcdef", "def"), strcspn("abcdef", "def"));
}
END_TEST

// ТЕСТЫs21_strpbrk
START_TEST(test_strpbrk_1) {
  const char str1[] = "Hello, World!";
  const char str2[] = "aeiou";
  ck_assert_ptr_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

START_TEST(test_strpbrk_2) {
  const char str1[] = "bcdfg";
  const char str2[] = "xyz";
  ck_assert_ptr_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

START_TEST(test_strpbrk_3) {
  const char str1[] = "Test";
  const char str2[] = "T";
  ck_assert_ptr_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

START_TEST(test_strpbrk_4) {
  const char str1[] = "12345";
  const char str2[] = "5";
  ck_assert_ptr_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

START_TEST(test_strpbrk_5) {
  const char str1[] = "Programming";
  const char str2[] = "xyz";
  ck_assert_ptr_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

START_TEST(test_strpbrk_6) {
  const char str1[] = "Find me!";
  const char str2[] = "!@#";
  ck_assert_ptr_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));
}
END_TEST

// ТЕСТЫs21_strrchr
START_TEST(test_strrchr_1) {
  const char str[] = "Hello, World!";
  ck_assert_ptr_eq(s21_strrchr(str, 'o'), strrchr(str, 'o'));
}
END_TEST

START_TEST(test_strrchr_2) {
  const char str[] = "Test";
  ck_assert_ptr_eq(s21_strrchr(str, 'Z'), strrchr(str, 'Z'));
}
END_TEST

START_TEST(test_strrchr_3) {
  const char str[] = "Programming";
  ck_assert_ptr_eq(s21_strrchr(str, '\0'), strrchr(str, '\0'));
}
END_TEST

START_TEST(test_strrchr_4) {
  const char str[] = "aaaaa";
  ck_assert_ptr_eq(s21_strrchr(str, 'a'), strrchr(str, 'a'));
}
END_TEST

START_TEST(test_strrchr_5) {
  const char str[] = "12321";
  ck_assert_ptr_eq(s21_strrchr(str, '1'), strrchr(str, '1'));
}
END_TEST

START_TEST(test_strrchr_6) {
  const char str[] = "Find last space here";
  ck_assert_ptr_eq(s21_strrchr(str, ' '), strrchr(str, ' '));
}
END_TEST

// ТЕСТЫs21_strstr
START_TEST(test_strstr_1) {
  ck_assert_ptr_eq(s21_strstr("Hello, World!", "World"),
                   strstr("Hello, World!", "World"));
}
END_TEST

START_TEST(test_strstr_2) {
  ck_assert_ptr_eq(s21_strstr("Hello", "xyz"), strstr("Hello", "xyz"));
}
END_TEST

START_TEST(test_strstr_3) {
  ck_assert_ptr_eq(s21_strstr("Test", ""), strstr("Test", ""));
}
END_TEST

START_TEST(test_strstr_4) {
  ck_assert_ptr_eq(s21_strstr("Programming", "gram"),
                   strstr("Programming", "gram"));
}
END_TEST

START_TEST(test_strstr_5) {
  ck_assert_ptr_eq(s21_strstr("abcdef", "abc"), strstr("abcdef", "abc"));
}
END_TEST

START_TEST(test_strstr_6) {
  ck_assert_ptr_eq(s21_strstr("Find needle in haystack", "needle"),
                   strstr("Find needle in haystack", "needle"));
}
END_TEST

// ТЕСТЫ s21_strtok
START_TEST(test_strtok_1) {
  char str1[] = "Hello,World,Test";
  char str2[] = "Hello,World,Test";
  char *tok1 = s21_strtok(str1, ",");
  char *tok2 = strtok(str2, ",");
  while (tok1 && tok2) {
    ck_assert_str_eq(tok1, tok2);
    tok1 = s21_strtok(NULL, ",");
    tok2 = strtok(NULL, ",");
  }
  ck_assert_ptr_eq(tok1, tok2);
}
END_TEST

START_TEST(test_strtok_2) {
  char str1[] = "one   two   three";
  char str2[] = "one   two   three";
  char *tok1 = s21_strtok(str1, " ");
  char *tok2 = strtok(str2, " ");
  while (tok1 && tok2) {
    ck_assert_str_eq(tok1, tok2);
    tok1 = s21_strtok(NULL, " ");
    tok2 = strtok(NULL, " ");
  }
}
END_TEST

START_TEST(test_strtok_3) {
  char str1[] = "a:b:c:d:e";
  char str2[] = "a:b:c:d:e";
  char *tok1 = s21_strtok(str1, ":");
  char *tok2 = strtok(str2, ":");
  while (tok1 && tok2) {
    ck_assert_str_eq(tok1, tok2);
    tok1 = s21_strtok(NULL, ":");
    tok2 = strtok(NULL, ":");
  }
}
END_TEST

START_TEST(test_strtok_4) {
  char str1[] = "NoDelimiters";
  char str2[] = "NoDelimiters";
  ck_assert_str_eq(s21_strtok(str1, ","), strtok(str2, ","));
}
END_TEST

START_TEST(test_strtok_5) {
  char str1[] = ",,,,,";
  char str2[] = ",,,,,";
  ck_assert_ptr_eq(s21_strtok(str1, ","), strtok(str2, ","));
}
END_TEST

START_TEST(test_strtok_6) {
  char str1[] = "test;data|here";
  char str2[] = "test;data|here";
  char *tok1 = s21_strtok(str1, ";|");
  char *tok2 = strtok(str2, ";|");
  while (tok1 && tok2) {
    ck_assert_str_eq(tok1, tok2);
    tok1 = s21_strtok(NULL, ";|");
    tok2 = strtok(NULL, ";|");
  }
}
END_TEST

// ТЕСТЫs21_strerror
START_TEST(test_strerror_1) {
  char *s21_msg = s21_strerror(0);
  char *std_msg = strerror(0);
  ck_assert_ptr_nonnull(s21_msg);
  ck_assert_ptr_nonnull(std_msg);
}
END_TEST

START_TEST(test_strerror_2) {
  char *s21_msg = s21_strerror(1);
  char *std_msg = strerror(1);
  ck_assert_ptr_nonnull(s21_msg);
  ck_assert_ptr_nonnull(std_msg);
}
END_TEST

START_TEST(test_strerror_3) {
  char *s21_msg = s21_strerror(2);
  ck_assert_ptr_nonnull(s21_msg);
}
END_TEST

START_TEST(test_strerror_4) {
  char *s21_msg = s21_strerror(-1);
  ck_assert_ptr_nonnull(s21_msg);
}
END_TEST

START_TEST(test_strerror_5) {
  char *s21_msg = s21_strerror(9999);
  ck_assert_ptr_nonnull(s21_msg);
}
END_TEST

START_TEST(test_strerror_6) {
  for (int i = 0; i < 50; i++) {
    char *s21_msg = s21_strerror(i);
    ck_assert_ptr_nonnull(s21_msg);
  }
}
END_TEST

// ТЕСТЫs21_sprintf %c
START_TEST(test_sprintf_c_1) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%c", 'A');
  int r2 = sprintf(std, "%c", 'A');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_c_2) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "Char: %c!", 'Z');
  int r2 = sprintf(std, "Char: %c!", 'Z');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_c_3) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%c %c %c", 'A', 'B', 'C');
  int r2 = sprintf(std, "%c %c %c", 'A', 'B', 'C');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_c_4) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%c", '\n');
  int r2 = sprintf(std, "%c", '\n');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_c_5) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%c", '0');
  int r2 = sprintf(std, "%c", '0');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_c_6) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%c", ' ');
  int r2 = sprintf(std, "%c", ' ');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// ТЕСТЫs21_sprintf %d
START_TEST(test_sprintf_d_1) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%d", 42);
  int r2 = sprintf(std, "%d", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_2) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%d", -42);
  int r2 = sprintf(std, "%d", -42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_3) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%d", 0);
  int r2 = sprintf(std, "%d", 0);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_4) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "Number: %d!", 12345);
  int r2 = sprintf(std, "Number: %d!", 12345);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_5) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%d %d %d", 1, 2, 3);
  int r2 = sprintf(std, "%d %d %d", 1, 2, 3);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_6) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%d", -999999);
  int r2 = sprintf(std, "%d", -999999);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// ТЕСТЫs21_sprintf %u
START_TEST(test_sprintf_u_1) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%u", 42);
  int r2 = sprintf(std, "%u", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_u_2) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%u", 0);
  int r2 = sprintf(std, "%u", 0);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_u_3) {
  char s21[100], std[100];
  unsigned int num = 4294967295U;
  int r1 = s21_sprintf(s21, "%u", num);
  int r2 = sprintf(std, "%u", num);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_u_4) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "Value: %u", 123456);
  int r2 = sprintf(std, "Value: %u", 123456);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_u_5) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%u %u", 100, 200);
  int r2 = sprintf(std, "%u %u", 100, 200);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_u_6) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%u", 999999);
  int r2 = sprintf(std, "%u", 999999);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// ТЕСТЫs21_sprintf %s
START_TEST(test_sprintf_s_1) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%s", "Hello");
  int r2 = sprintf(std, "%s", "Hello");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_2) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "String: %s!", "World");
  int r2 = sprintf(std, "String: %s!", "World");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_3) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%s %s", "Hello", "World");
  int r2 = sprintf(std, "%s %s", "Hello", "World");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_4) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%s", "");
  int r2 = sprintf(std, "%s", "");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_5) {
  char s21[200], std[200];
  int r1 =
      s21_sprintf(s21, "%s", "This is a very long string for testing purposes");
  int r2 =
      sprintf(std, "%s", "This is a very long string for testing purposes");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_6) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%s", "Test123");
  int r2 = sprintf(std, "%s", "Test123");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// ТЕСТЫs21_sprintf %f
START_TEST(test_sprintf_f_1) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%f", 3.14);
  int r2 = sprintf(std, "%f", 3.14);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_2) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%f", -3.14);
  int r2 = sprintf(std, "%f", -3.14);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_3) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%f", 0.0);
  int r2 = sprintf(std, "%f", 0.0);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_4) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%.2f", 3.14159);
  int r2 = sprintf(std, "%.2f", 3.14159);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_5) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%.0f", 9.99);
  int r2 = sprintf(std, "%.0f", 9.99);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_6) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%f", 123.456789);
  int r2 = sprintf(std, "%f", 123.456789);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// КОМБИНИРОВАННЫЕ ТЕСТЫ
START_TEST(test_sprintf_mixed_1) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "Int: %d, String: %s", 42, "Test");
  int r2 = sprintf(std, "Int: %d, String: %s", 42, "Test");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_mixed_2) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "Float: %.2f, Char: %c", 3.14, 'A');
  int r2 = sprintf(std, "Float: %.2f, Char: %c", 3.14, 'A');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_mixed_3) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "%s: %d, %f", "Result", 100, 99.99);
  int r2 = sprintf(std, "%s: %d, %f", "Result", 100, 99.99);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_mixed_4) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "%c%c%c %d %u", 'A', 'B', 'C', -5, 10);
  int r2 = sprintf(std, "%c%c%c %d %u", 'A', 'B', 'C', -5, 10);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_mixed_5) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "Test %s with %d values and %.1f float", "string",
                       42, 3.1);
  int r2 =
      sprintf(std, "Test %s with %d values and %.1f float", "string", 42, 3.1);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_mixed_6) {
  char s21[300], std[300];
  int r1 =
      s21_sprintf(s21, "Complex: %d %u %s %c %f", -100, 200, "text", 'X', 2.5);
  int r2 = sprintf(std, "Complex: %d %u %s %c %f", -100, 200, "text", 'X', 2.5);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// Комплексные тесты

// Тесты %d с флагами и шириной
START_TEST(test_sprintf_d_width_plus) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%+10d", 42);
  int r2 = sprintf(std, "%+10d", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_width_minus) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%-10d", 42);
  int r2 = sprintf(std, "%-10d", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_width_space) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "% 10d", 42);
  int r2 = sprintf(std, "% 10d", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_precision_5) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%.5d", 42);
  int r2 = sprintf(std, "%.5d", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_width_precision) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%10.5d", 42);
  int r2 = sprintf(std, "%10.5d", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_hd) {
  char s21[100], std[100];
  short val = 123;
  int r1 = s21_sprintf(s21, "%hd", val);
  int r2 = sprintf(std, "%hd", val);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_ld) {
  char s21[100], std[100];
  long val = 1234567890L;
  int r1 = s21_sprintf(s21, "%ld", val);
  int r2 = sprintf(std, "%ld", val);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_plus_space) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%+d", 42);
  int r2 = sprintf(std, "%+d", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_minus_width_precision) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%-15.10d", 42);
  int r2 = sprintf(std, "%-15.10d", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_d_negative_plus) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%+d", -42);
  int r2 = sprintf(std, "%+d", -42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// Тесты %u с флагами и шириной
START_TEST(test_sprintf_u_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%10u", 42);
  int r2 = sprintf(std, "%10u", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_u_minus_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%-10u", 42);
  int r2 = sprintf(std, "%-10u", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_hu) {
  char s21[100], std[100];
  unsigned short val = 65535;
  int r1 = s21_sprintf(s21, "%hu", val);
  int r2 = sprintf(std, "%hu", val);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_lu) {
  char s21[100], std[100];
  unsigned long val = 4000000000UL;
  int r1 = s21_sprintf(s21, "%lu", val);
  int r2 = sprintf(std, "%lu", val);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_u_precision) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%.8u", 42);
  int r2 = sprintf(std, "%.8u", 42);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// Тесты %f с флагами, шириной и точностью
START_TEST(test_sprintf_f_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%15f", 3.14);
  int r2 = sprintf(std, "%15f", 3.14);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_minus_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%-15f", 3.14);
  int r2 = sprintf(std, "%-15f", 3.14);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_plus_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%+15f", 3.14);
  int r2 = sprintf(std, "%+15f", 3.14);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_space_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "% 15f", 3.14);
  int r2 = sprintf(std, "% 15f", 3.14);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_width_precision) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%10.2f", 3.14159);
  int r2 = sprintf(std, "%10.2f", 3.14159);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_precision_1) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%.1f", 3.14159);
  int r2 = sprintf(std, "%.1f", 3.14159);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_precision_3) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%.3f", 3.14159);
  int r2 = sprintf(std, "%.3f", 3.14159);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_plus_negative) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%+f", -3.14);
  int r2 = sprintf(std, "%+f", -3.14);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_space_negative) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "% f", -3.14);
  int r2 = sprintf(std, "% f", -3.14);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_f_minus_width_precision) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%-15.4f", 3.14159);
  int r2 = sprintf(std, "%-15.4f", 3.14159);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// Тесты %s с флагами, шириной и точностью
START_TEST(test_sprintf_s_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%15s", "Hello");
  int r2 = sprintf(std, "%15s", "Hello");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_minus_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%-15s", "Hello");
  int r2 = sprintf(std, "%-15s", "Hello");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_precision) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%.3s", "Hello");
  int r2 = sprintf(std, "%.3s", "Hello");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_width_precision) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%10.5s", "HelloWorld");
  int r2 = sprintf(std, "%10.5s", "HelloWorld");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_s_minus_width_precision) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%-10.5s", "HelloWorld");
  int r2 = sprintf(std, "%-10.5s", "HelloWorld");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// Тесты %c с флагами и шириной
START_TEST(test_sprintf_c_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%5c", 'X');
  int r2 = sprintf(std, "%5c", 'X');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_c_minus_width) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%-5c", 'X');
  int r2 = sprintf(std, "%-5c", 'X');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_c_width_10) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%10c", 'A');
  int r2 = sprintf(std, "%10c", 'A');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// Тесты %% (процент)
START_TEST(test_sprintf_percent_simple) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "%%");
  int r2 = sprintf(std, "%%");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_percent_in_text) {
  char s21[100], std[100];
  int r1 = s21_sprintf(s21, "100%% complete");
  int r2 = sprintf(std, "100%% complete");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// Комплексные комбинированные тесты
START_TEST(test_sprintf_combo_1) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "%+10d %-15s %.2f", 42, "Test", 3.14159);
  int r2 = sprintf(std, "%+10d %-15s %.2f", 42, "Test", 3.14159);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_combo_2) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "%-10.5d %10.3f %5c", 123, 45.678, 'Z');
  int r2 = sprintf(std, "%-10.5d %10.3f %5c", 123, 45.678, 'Z');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_combo_3) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "% d %+f %-10s", 100, 2.5, "end");
  int r2 = sprintf(std, "% d %+f %-10s", 100, 2.5, "end");
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_combo_4) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "%10u %.4f %c %%", 999, 1.2345, '!');
  int r2 = sprintf(std, "%10u %.4f %c %%", 999, 1.2345, '!');
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_combo_5) {
  char s21[300], std[300];
  short sh = 32000;
  long lg = 2147483647L;
  int r1 = s21_sprintf(s21, "%hd %ld %10.2f", sh, lg, 99.99);
  int r2 = sprintf(std, "%hd %ld %10.2f", sh, lg, 99.99);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

START_TEST(test_sprintf_combo_6) {
  char s21[200], std[200];
  int r1 = s21_sprintf(s21, "%+15.10d %-20.5s %.0f", 42, "String", 123.456);
  int r2 = sprintf(std, "%+15.10d %-20.5s %.0f", 42, "String", 123.456);
  ck_assert_str_eq(s21, std);
  ck_assert_int_eq(r1, r2);
}
END_TEST

// flags

START_TEST(sprintf_flag_plus_d) {
  char std[100], s21[100];
  int val = 42;
  sprintf(std, "%+d", val);
  s21_sprintf(s21, "%+d", val);
  ck_assert_str_eq(std, s21);
}
END_TEST

START_TEST(sprintf_flag_plus_negative_d) {
  char std[100], s21[100];
  int val = -42;
  sprintf(std, "%+d", val);
  s21_sprintf(s21, "%+d", val);
  ck_assert_str_eq(std, s21);
}
END_TEST

START_TEST(sprintf_flag_space_d) {
  char std[100], s21[100];
  int val = 42;
  sprintf(std, "% d", val);
  s21_sprintf(s21, "% d", val);
  ck_assert_str_eq(std, s21);
}
END_TEST

START_TEST(sprintf_flag_space_negative_d) {
  char std[100], s21[100];
  int val = -42;
  sprintf(std, "% d", val);
  s21_sprintf(s21, "% d", val);
  ck_assert_str_eq(std, s21);
}
END_TEST

START_TEST(sprintf_flag_minus_s) {
  char std[100], s21[100];
  sprintf(std, "%-10s", "Hi");
  s21_sprintf(s21, "%-10s", "Hi");
  ck_assert_str_eq(std, s21);
}
END_TEST

START_TEST(sprintf_flag_minus_d) {
  char std[100], s21[100];
  sprintf(std, "%-10d", 123);
  s21_sprintf(s21, "%-10d", 123);
  ck_assert_str_eq(std, s21);
}
END_TEST

START_TEST(sprintf_flag_plus_f) {
  char std[100], s21[100];
  double val = 3.14;
  sprintf(std, "%+f", val);
  s21_sprintf(s21, "%+f", val);
  ck_assert_str_eq(std, s21);
}
END_TEST

START_TEST(sprintf_flag_space_f) {
  char std[100], s21[100];
  double val = 3.14;
  sprintf(std, "% f", val);
  s21_sprintf(s21, "% f", val);
  ck_assert_str_eq(std, s21);
}
END_TEST

START_TEST(sprintf_flag_minus_f) {
  char std[100], s21[100];
  double val = 3.14;
  sprintf(std, "%-10.2f", val);
  s21_sprintf(s21, "%-10.2f", val);
  ck_assert_str_eq(std, s21);
}
END_TEST

// tests for s21_to_upper
START_TEST(test_s21_to_upper_basic) {
  char *res = s21_to_upper("hello");
  ck_assert_str_eq(res, "HELLO");
  free(res);
}
END_TEST

START_TEST(test_s21_to_upper_mixed) {
  char *res = s21_to_upper("HeLLo123!");
  ck_assert_str_eq(res, "HELLO123!");
  free(res);
}
END_TEST

START_TEST(test_s21_to_upper_empty) {
  char *res = s21_to_upper("");
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_s21_to_upper_nonalpha) {
  char *res = s21_to_upper("12345!?");
  ck_assert_str_eq(res, "12345!?");
  free(res);
}
END_TEST

START_TEST(test_s21_to_upper_null) {
  ck_assert_ptr_eq(s21_to_upper(NULL), NULL);
}
END_TEST

START_TEST(test_s21_to_upper_russian) {
  char *res = s21_to_upper("привет");
  ck_assert_str_eq(res, "привет");
  free(res);
}
END_TEST

// tests for s21_to_lower

START_TEST(test_s21_to_lower_basic) {
  char *res = s21_to_lower("HELLO");
  ck_assert_str_eq(res, "hello");
  free(res);
}
END_TEST

START_TEST(test_s21_to_lower_mixed) {
  char *res = s21_to_lower("HeLLo123!");
  ck_assert_str_eq(res, "hello123!");
  free(res);
}
END_TEST

START_TEST(test_s21_to_lower_empty) {
  char *res = s21_to_lower("");
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_s21_to_lower_nonalpha) {
  char *res = s21_to_lower("12345!?");
  ck_assert_str_eq(res, "12345!?");
  free(res);
}
END_TEST

START_TEST(test_s21_to_lower_null) {
  ck_assert_ptr_eq(s21_to_lower(NULL), NULL);
}
END_TEST

START_TEST(test_s21_to_lower_unicode) {
  char *res = s21_to_lower("ПрИвЕт");
  ck_assert_str_eq(res, "ПрИвЕт");
  free(res);
}
END_TEST

// tests for s21_insert

START_TEST(test_s21_insert_basic) {
  char *res = s21_insert("HelloWorld", " ", 5);
  ck_assert_str_eq(res, "Hello World");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_beginning) {
  char *res = s21_insert("World", "Hello ", 0);
  ck_assert_str_eq(res, "Hello World");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_end) {
  char *res = s21_insert("Hello", " World", 5);
  ck_assert_str_eq(res, "Hello World");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_invalid_index) {
  ck_assert_ptr_eq(s21_insert("Hello", "World", 100), NULL);
}
END_TEST

START_TEST(test_s21_insert_empty_src) {
  char *res = s21_insert("", "Hello", 0);
  ck_assert_str_eq(res, "Hello");
  free(res);
}
END_TEST

START_TEST(test_s21_insert_null) {
  ck_assert_ptr_eq(s21_insert(NULL, "Hello", 0), NULL);
  ck_assert_ptr_eq(s21_insert("Hello", NULL, 0), NULL);
}
END_TEST

// test for s21_trim
START_TEST(test_s21_trim_basic) {
  char *res = s21_trim("  hello  ", " ");
  ck_assert_str_eq(res, "hello");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_emptytrim) {
  char *res = s21_trim("  hello  ", "");
  ck_assert_str_eq(res, "  hello  ");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_custom_chars) {
  char *res = s21_trim("***hello***", "*");
  ck_assert_str_eq(res, "hello");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_no_s21_trim_needed) {
  char *res = s21_trim("hello", " ");
  ck_assert_str_eq(res, "hello");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_all_s21_trimmed) {
  char *res = s21_trim("*****", "*");
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_empty_src) {
  char *res = s21_trim("", " ");
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_s21_trim_null) {
  ck_assert_ptr_eq(s21_trim(NULL, " "), NULL);
  ck_assert_ptr_eq(s21_trim("  test  ", NULL), NULL);
}
END_TEST

// СОЗДАНИЕ SUITES

Suite *string_suite(void) {
  Suite *s = suite_create("s21_string");

  TCase *tc_strlen = tcase_create("strlen");
  TCase *tc_memchr = tcase_create("memchr");
  TCase *tc_memcmp = tcase_create("memcmp");
  TCase *tc_memcpy = tcase_create("memcpy");
  TCase *tc_memset = tcase_create("memset");
  TCase *tc_strchr = tcase_create("strchr");
  TCase *tc_strncmp = tcase_create("strncmp");
  TCase *tc_strncpy = tcase_create("strncpy");
  TCase *tc_strncat = tcase_create("strncat");
  TCase *tc_strcspn = tcase_create("strcspn");
  TCase *tc_strpbrk = tcase_create("strpbrk");
  TCase *tc_strrchr = tcase_create("strrchr");
  TCase *tc_strstr = tcase_create("strstr");
  TCase *tc_strtok = tcase_create("strtok");
  TCase *tc_strerror = tcase_create("strerror");

  TCase *tc_s21_to_upper = tcase_create("s21_to_upper");
  TCase *tc_s21_to_lower = tcase_create("s21_to_lower");
  TCase *tc_s21_insert = tcase_create("s21_insert");
  TCase *tc_s21_trim = tcase_create("s21_trim");

  // strlen
  tcase_add_test(tc_strlen, test_strlen_1);
  tcase_add_test(tc_strlen, test_strlen_2);
  tcase_add_test(tc_strlen, test_strlen_3);
  tcase_add_test(tc_strlen, test_strlen_4);
  tcase_add_test(tc_strlen, test_strlen_5);
  tcase_add_test(tc_strlen, test_strlen_6);

  // memchr
  tcase_add_test(tc_memchr, test_memchr_1);
  tcase_add_test(tc_memchr, test_memchr_2);
  tcase_add_test(tc_memchr, test_memchr_3);
  tcase_add_test(tc_memchr, test_memchr_4);
  tcase_add_test(tc_memchr, test_memchr_5);
  tcase_add_test(tc_memchr, test_memchr_6);

  // memcmp
  tcase_add_test(tc_memcmp, test_memcmp_1);
  tcase_add_test(tc_memcmp, test_memcmp_2);
  tcase_add_test(tc_memcmp, test_memcmp_3);
  tcase_add_test(tc_memcmp, test_memcmp_4);
  tcase_add_test(tc_memcmp, test_memcmp_5);
  tcase_add_test(tc_memcmp, test_memcmp_6);

  // memcpy
  tcase_add_test(tc_memcpy, test_memcpy_1);
  tcase_add_test(tc_memcpy, test_memcpy_2);
  tcase_add_test(tc_memcpy, test_memcpy_3);
  tcase_add_test(tc_memcpy, test_memcpy_4);
  tcase_add_test(tc_memcpy, test_memcpy_5);
  tcase_add_test(tc_memcpy, test_memcpy_6);

  // memset
  tcase_add_test(tc_memset, test_memset_1);
  tcase_add_test(tc_memset, test_memset_2);
  tcase_add_test(tc_memset, test_memset_3);
  tcase_add_test(tc_memset, test_memset_4);
  tcase_add_test(tc_memset, test_memset_5);
  tcase_add_test(tc_memset, test_memset_6);

  // strchr
  tcase_add_test(tc_strchr, test_strchr_1);
  tcase_add_test(tc_strchr, test_strchr_2);
  tcase_add_test(tc_strchr, test_strchr_3);
  tcase_add_test(tc_strchr, test_strchr_4);
  tcase_add_test(tc_strchr, test_strchr_5);
  tcase_add_test(tc_strchr, test_strchr_6);

  // strncmp
  tcase_add_test(tc_strncmp, test_strncmp_1);
  tcase_add_test(tc_strncmp, test_strncmp_2);
  tcase_add_test(tc_strncmp, test_strncmp_3);
  tcase_add_test(tc_strncmp, test_strncmp_4);
  tcase_add_test(tc_strncmp, test_strncmp_5);
  tcase_add_test(tc_strncmp, test_strncmp_6);

  // strncpy
  tcase_add_test(tc_strncpy, test_strncpy_1);
  tcase_add_test(tc_strncpy, test_strncpy_2);
  tcase_add_test(tc_strncpy, test_strncpy_3);
  tcase_add_test(tc_strncpy, test_strncpy_4);
  tcase_add_test(tc_strncpy, test_strncpy_5);
  tcase_add_test(tc_strncpy, test_strncpy_6);

  // strncat
  tcase_add_test(tc_strncat, test_strncat_1);
  tcase_add_test(tc_strncat, test_strncat_2);
  tcase_add_test(tc_strncat, test_strncat_3);
  tcase_add_test(tc_strncat, test_strncat_4);
  tcase_add_test(tc_strncat, test_strncat_5);
  tcase_add_test(tc_strncat, test_strncat_6);

  // strcspn
  tcase_add_test(tc_strcspn, test_strcspn_1);
  tcase_add_test(tc_strcspn, test_strcspn_2);
  tcase_add_test(tc_strcspn, test_strcspn_3);
  tcase_add_test(tc_strcspn, test_strcspn_4);
  tcase_add_test(tc_strcspn, test_strcspn_5);
  tcase_add_test(tc_strcspn, test_strcspn_6);

  // strpbrk
  tcase_add_test(tc_strpbrk, test_strpbrk_1);
  tcase_add_test(tc_strpbrk, test_strpbrk_2);
  tcase_add_test(tc_strpbrk, test_strpbrk_3);
  tcase_add_test(tc_strpbrk, test_strpbrk_4);
  tcase_add_test(tc_strpbrk, test_strpbrk_5);
  tcase_add_test(tc_strpbrk, test_strpbrk_6);

  // strrchr
  tcase_add_test(tc_strrchr, test_strrchr_1);
  tcase_add_test(tc_strrchr, test_strrchr_2);
  tcase_add_test(tc_strrchr, test_strrchr_3);
  tcase_add_test(tc_strrchr, test_strrchr_4);
  tcase_add_test(tc_strrchr, test_strrchr_5);
  tcase_add_test(tc_strrchr, test_strrchr_6);

  // strstr
  tcase_add_test(tc_strstr, test_strstr_1);
  tcase_add_test(tc_strstr, test_strstr_2);
  tcase_add_test(tc_strstr, test_strstr_3);
  tcase_add_test(tc_strstr, test_strstr_4);
  tcase_add_test(tc_strstr, test_strstr_5);
  tcase_add_test(tc_strstr, test_strstr_6);

  // strtok
  tcase_add_test(tc_strtok, test_strtok_1);
  tcase_add_test(tc_strtok, test_strtok_2);
  tcase_add_test(tc_strtok, test_strtok_3);
  tcase_add_test(tc_strtok, test_strtok_4);
  tcase_add_test(tc_strtok, test_strtok_5);
  tcase_add_test(tc_strtok, test_strtok_6);

  // strerror
  tcase_add_test(tc_strerror, test_strerror_1);
  tcase_add_test(tc_strerror, test_strerror_2);
  tcase_add_test(tc_strerror, test_strerror_3);
  tcase_add_test(tc_strerror, test_strerror_4);
  tcase_add_test(tc_strerror, test_strerror_5);
  tcase_add_test(tc_strerror, test_strerror_6);

  // s21_to_upper
  tcase_add_test(tc_s21_to_upper, test_s21_to_upper_basic);
  tcase_add_test(tc_s21_to_upper, test_s21_to_upper_mixed);
  tcase_add_test(tc_s21_to_upper, test_s21_to_upper_empty);
  tcase_add_test(tc_s21_to_upper, test_s21_to_upper_nonalpha);
  tcase_add_test(tc_s21_to_upper, test_s21_to_upper_null);
  tcase_add_test(tc_s21_to_upper, test_s21_to_upper_russian);

  // s21_to_lower
  tcase_add_test(tc_s21_to_lower, test_s21_to_lower_basic);
  tcase_add_test(tc_s21_to_lower, test_s21_to_lower_mixed);
  tcase_add_test(tc_s21_to_lower, test_s21_to_lower_empty);
  tcase_add_test(tc_s21_to_lower, test_s21_to_lower_nonalpha);
  tcase_add_test(tc_s21_to_lower, test_s21_to_lower_null);
  tcase_add_test(tc_s21_to_lower, test_s21_to_lower_unicode);

  // s21_insert
  tcase_add_test(tc_s21_insert, test_s21_insert_basic);
  tcase_add_test(tc_s21_insert, test_s21_insert_beginning);
  tcase_add_test(tc_s21_insert, test_s21_insert_end);
  tcase_add_test(tc_s21_insert, test_s21_insert_invalid_index);
  tcase_add_test(tc_s21_insert, test_s21_insert_empty_src);
  tcase_add_test(tc_s21_insert, test_s21_insert_null);

  // s21_trim
  tcase_add_test(tc_s21_trim, test_s21_trim_basic);
  tcase_add_test(tc_s21_trim, test_s21_trim_emptytrim);
  tcase_add_test(tc_s21_trim, test_s21_trim_custom_chars);
  tcase_add_test(tc_s21_trim, test_s21_trim_no_s21_trim_needed);
  tcase_add_test(tc_s21_trim, test_s21_trim_all_s21_trimmed);
  tcase_add_test(tc_s21_trim, test_s21_trim_empty_src);
  tcase_add_test(tc_s21_trim, test_s21_trim_null);  // test_s21_trim_emptytrim

  suite_add_tcase(s, tc_s21_to_upper);
  suite_add_tcase(s, tc_s21_to_lower);
  suite_add_tcase(s, tc_s21_insert);
  suite_add_tcase(s, tc_s21_trim);

  suite_add_tcase(s, tc_strlen);
  suite_add_tcase(s, tc_memchr);
  suite_add_tcase(s, tc_memcmp);
  suite_add_tcase(s, tc_memcpy);
  suite_add_tcase(s, tc_memset);
  suite_add_tcase(s, tc_strchr);
  suite_add_tcase(s, tc_strncmp);
  suite_add_tcase(s, tc_strncpy);
  suite_add_tcase(s, tc_strncat);
  suite_add_tcase(s, tc_strcspn);
  suite_add_tcase(s, tc_strpbrk);
  suite_add_tcase(s, tc_strrchr);
  suite_add_tcase(s, tc_strstr);
  suite_add_tcase(s, tc_strtok);
  suite_add_tcase(s, tc_strerror);

  return s;
}

Suite *sprintf_suite(void) {
  Suite *s = suite_create("s21_sprintf");

  TCase *tc_c = tcase_create("sprintf_c");
  TCase *tc_d = tcase_create("sprintf_d");
  TCase *tc_u = tcase_create("sprintf_u");
  TCase *tc_s = tcase_create("sprintf_s");
  TCase *tc_f = tcase_create("sprintf_f");
  TCase *tc_mixed = tcase_create("sprintf_mixed");
  TCase *tc_comp = tcase_create("comprehensive");
  TCase *tc_sprintf_flags = tcase_create("sprintf_flags");

  // %c
  tcase_add_test(tc_c, test_sprintf_c_1);
  tcase_add_test(tc_c, test_sprintf_c_2);
  tcase_add_test(tc_c, test_sprintf_c_3);
  tcase_add_test(tc_c, test_sprintf_c_4);
  tcase_add_test(tc_c, test_sprintf_c_5);
  tcase_add_test(tc_c, test_sprintf_c_6);

  // %d
  tcase_add_test(tc_d, test_sprintf_d_1);
  tcase_add_test(tc_d, test_sprintf_d_2);
  tcase_add_test(tc_d, test_sprintf_d_3);
  tcase_add_test(tc_d, test_sprintf_d_4);
  tcase_add_test(tc_d, test_sprintf_d_5);
  tcase_add_test(tc_d, test_sprintf_d_6);

  // %u
  tcase_add_test(tc_u, test_sprintf_u_1);
  tcase_add_test(tc_u, test_sprintf_u_2);
  tcase_add_test(tc_u, test_sprintf_u_3);
  tcase_add_test(tc_u, test_sprintf_u_4);
  tcase_add_test(tc_u, test_sprintf_u_5);
  tcase_add_test(tc_u, test_sprintf_u_6);

  // %s
  tcase_add_test(tc_s, test_sprintf_s_1);
  tcase_add_test(tc_s, test_sprintf_s_2);
  tcase_add_test(tc_s, test_sprintf_s_3);
  tcase_add_test(tc_s, test_sprintf_s_4);
  tcase_add_test(tc_s, test_sprintf_s_5);
  tcase_add_test(tc_s, test_sprintf_s_6);

  // %f
  tcase_add_test(tc_f, test_sprintf_f_1);
  tcase_add_test(tc_f, test_sprintf_f_2);
  tcase_add_test(tc_f, test_sprintf_f_3);
  tcase_add_test(tc_f, test_sprintf_f_4);
  tcase_add_test(tc_f, test_sprintf_f_5);
  tcase_add_test(tc_f, test_sprintf_f_6);

  // Mixed

  tcase_add_test(tc_mixed, test_sprintf_mixed_1);
  tcase_add_test(tc_mixed, test_sprintf_mixed_2);
  tcase_add_test(tc_mixed, test_sprintf_mixed_3);
  tcase_add_test(tc_mixed, test_sprintf_mixed_4);
  tcase_add_test(tc_mixed, test_sprintf_mixed_5);
  tcase_add_test(tc_mixed, test_sprintf_mixed_6);

  // Дополнительные тесты
  tcase_add_test(tc_comp, test_sprintf_d_width_plus);
  tcase_add_test(tc_comp, test_sprintf_d_width_minus);
  tcase_add_test(tc_comp, test_sprintf_d_width_space);
  tcase_add_test(tc_comp, test_sprintf_d_precision_5);
  tcase_add_test(tc_comp, test_sprintf_d_width_precision);
  tcase_add_test(tc_comp, test_sprintf_hd);
  tcase_add_test(tc_comp, test_sprintf_ld);
  tcase_add_test(tc_comp, test_sprintf_d_plus_space);
  tcase_add_test(tc_comp, test_sprintf_d_minus_width_precision);
  tcase_add_test(tc_comp, test_sprintf_d_negative_plus);
  tcase_add_test(tc_comp, test_sprintf_u_width);
  tcase_add_test(tc_comp, test_sprintf_u_minus_width);
  tcase_add_test(tc_comp, test_sprintf_hu);
  tcase_add_test(tc_comp, test_sprintf_lu);
  tcase_add_test(tc_comp, test_sprintf_u_precision);
  tcase_add_test(tc_comp, test_sprintf_f_width);
  tcase_add_test(tc_comp, test_sprintf_f_minus_width);
  tcase_add_test(tc_comp, test_sprintf_f_plus_width);
  tcase_add_test(tc_comp, test_sprintf_f_space_width);
  tcase_add_test(tc_comp, test_sprintf_f_width_precision);
  tcase_add_test(tc_comp, test_sprintf_f_precision_1);
  tcase_add_test(tc_comp, test_sprintf_f_precision_3);
  tcase_add_test(tc_comp, test_sprintf_f_plus_negative);
  tcase_add_test(tc_comp, test_sprintf_f_space_negative);
  tcase_add_test(tc_comp, test_sprintf_f_minus_width_precision);
  tcase_add_test(tc_comp, test_sprintf_s_width);
  tcase_add_test(tc_comp, test_sprintf_s_minus_width);
  tcase_add_test(tc_comp, test_sprintf_s_precision);
  tcase_add_test(tc_comp, test_sprintf_s_width_precision);
  tcase_add_test(tc_comp, test_sprintf_s_minus_width_precision);
  tcase_add_test(tc_comp, test_sprintf_c_width);
  tcase_add_test(tc_comp, test_sprintf_c_minus_width);
  tcase_add_test(tc_comp, test_sprintf_c_width_10);
  tcase_add_test(tc_comp, test_sprintf_percent_simple);
  tcase_add_test(tc_comp, test_sprintf_percent_in_text);
  tcase_add_test(tc_comp, test_sprintf_combo_1);
  tcase_add_test(tc_comp, test_sprintf_combo_2);
  tcase_add_test(tc_comp, test_sprintf_combo_3);
  tcase_add_test(tc_comp, test_sprintf_combo_4);
  tcase_add_test(tc_comp, test_sprintf_combo_5);
  tcase_add_test(tc_comp, test_sprintf_combo_6);

  tcase_add_test(tc_sprintf_flags, sprintf_flag_plus_d);
  tcase_add_test(tc_sprintf_flags, sprintf_flag_plus_negative_d);
  tcase_add_test(tc_sprintf_flags, sprintf_flag_space_d);
  tcase_add_test(tc_sprintf_flags, sprintf_flag_space_negative_d);
  tcase_add_test(tc_sprintf_flags, sprintf_flag_minus_s);
  tcase_add_test(tc_sprintf_flags, sprintf_flag_minus_d);
  tcase_add_test(tc_sprintf_flags, sprintf_flag_plus_f);
  tcase_add_test(tc_sprintf_flags, sprintf_flag_space_f);
  tcase_add_test(tc_sprintf_flags, sprintf_flag_minus_f);

  suite_add_tcase(s, tc_c);
  suite_add_tcase(s, tc_d);
  suite_add_tcase(s, tc_u);
  suite_add_tcase(s, tc_s);
  suite_add_tcase(s, tc_f);
  suite_add_tcase(s, tc_mixed);
  suite_add_tcase(s, tc_comp);
  suite_add_tcase(s, tc_sprintf_flags);

  return s;
}

int main(void) {
  int failed = 0;

  Suite *s1 = string_suite();
  Suite *s2 = sprintf_suite();

  SRunner *sr = srunner_create(s1);
  srunner_add_suite(sr, s2);

  srunner_run_all(sr, CK_NORMAL);
  failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (failed == 0) ? 0 : 1;
}