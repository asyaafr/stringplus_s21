#include <math.h>
#include <stdarg.h>

#include "s21_string.h"

void s21_itoa(int value, char *string) {
  int i = 0;
  int is_negative = 0;

  if (value == 0) {
    string[i++] = '0';
    string[i] = '\0';
    return;
  }

  if (value < 0) {
    is_negative = 1;
    value = -value;
  }

  while (value != 0) {
    string[i++] = (value % 10) + '0';
    value /= 10;
  }

  if (is_negative) string[i++] = '-';
  string[i] = '\0';

  for (int j = 0, k = i - 1; j < k; j++, k--) {
    char tmp = string[j];
    string[j] = string[k];
    string[k] = tmp;
  }
}

void s21_utoa(unsigned long value, char *buffer) {
  int i = 0;
  if (value == 0) {
    buffer[i++] = '0';
  }

  while (value != 0) {
    buffer[i++] = value % 10 + '0';
    value /= 10;
  }

  buffer[i] = '\0';

  for (int j = 0, k = i - 1; j < k; j++, k--) {
    char tmp = buffer[j];
    buffer[j] = buffer[k];
    buffer[k] = tmp;
  }
}

const char *flags_parser(const char *format, Flags *flags) {
  while (*format == '+' || *format == '-' || *format == ' ' || *format == '0') {
    switch (*format) {
      case '-':
        flags->minus = 1;
        flags->zero = 0;
        break;
      case '+':
        flags->plus = 1;
        break;
      case ' ':
        flags->space = 1;
        break;
      case '0':
        if (!flags->minus) {
          flags->zero = 1;
        }
        break;
    }
    format++;
  }
  return format;
}

const char *format_parser(const char *format, Flags *flags) {
  s21_memset(flags, 0, sizeof(*flags));
  format = flags_parser(format, flags);

  while (*format >= '0' && *format <= '9') {
    flags->width = flags->width * 10 + (*format - '0');
    format++;
  }

  if (*format == '.') {
    format++;
    flags->precision = 0;
    while (*format >= '0' && *format <= '9') {
      flags->precision = flags->precision * 10 + (*format - '0');
      format++;
    }
  } else {
    flags->precision = -1;
  }

  if (*format == 'h' || *format == 'l') {
    flags->length = *format;
    format++;
  }

  flags->specifier = *format;
  format++;

  return format;
}

void apply_width_and_padding(char **out, const char *str, int len, Flags *flags,
                             int *written) {
  int padding = (flags->width > len) ? (flags->width - len) : 0;

  if (!flags->minus && padding > 0) {
    for (int i = 0; i < padding; i++) {
      **out = ' ';
      (*out)++;
      (*written)++;
    }
  }

  for (int i = 0; i < len; i++) {
    **out = str[i];
    (*out)++;
    (*written)++;
  }

  if (flags->minus && padding > 0) {
    for (int i = 0; i < padding; i++) {
      **out = ' ';
      (*out)++;
      (*written)++;
    }
  }
}

int process_d(char **out, va_list *args, Flags *flags) {
  long val;
  if (flags->length == 'h') {
    val = (short)va_arg(*args, int);
  } else if (flags->length == 'l') {
    val = va_arg(*args, long);
  } else {
    val = va_arg(*args, int);
  }

  char result[100];
  int idx = 0;
  int is_neg = val < 0;

  if (is_neg) val = -val;

  char num_buf[50];
  s21_utoa(val, num_buf);
  int num_len = s21_strlen(num_buf);

  int precision = flags->precision;
  int zeros = (precision > num_len) ? (precision - num_len) : 0;

  if (is_neg) {
    result[idx++] = '-';
  } else if (flags->plus) {
    result[idx++] = '+';
  } else if (flags->space) {
    result[idx++] = ' ';
  }

  for (int i = 0; i < zeros; i++) {
    result[idx++] = '0';
  }

  for (int i = 0; i < num_len; i++) {
    result[idx++] = num_buf[i];
  }
  result[idx] = '\0';

  int written = 0;
  apply_width_and_padding(out, result, idx, flags, &written);
  **out = '\0';
  return written;
}

int process_u(char **out, va_list *args, Flags *flags) {
  unsigned long val;
  if (flags->length == 'h') {
    val = (unsigned short)va_arg(*args, unsigned int);
  } else if (flags->length == 'l') {
    val = va_arg(*args, unsigned long);
  } else {
    val = va_arg(*args, unsigned int);
  }

  char result[100];
  int idx = 0;

  char num_buf[50];
  s21_utoa(val, num_buf);
  int num_len = s21_strlen(num_buf);

  int precision = flags->precision;
  int zeros = (precision > num_len) ? (precision - num_len) : 0;

  for (int i = 0; i < zeros; i++) {
    result[idx++] = '0';
  }

  for (int i = 0; i < num_len; i++) {
    result[idx++] = num_buf[i];
  }
  result[idx] = '\0';

  int written = 0;
  apply_width_and_padding(out, result, idx, flags, &written);
  **out = '\0';
  return written;
}

int process_s(char **out, va_list *args, Flags *flags) {
  char *val = va_arg(*args, char *);
  if (!val) val = "(null)";

  int len = s21_strlen(val);

  if (flags->precision >= 0 && flags->precision < len) {
    len = flags->precision;
  }

  int written = 0;
  apply_width_and_padding(out, val, len, flags, &written);
  **out = '\0';
  return written;
}

int process_c(char **out, va_list *args, Flags *flags) {
  char c = (char)va_arg(*args, int);
  char str[2] = {c, '\0'};

  int written = 0;
  apply_width_and_padding(out, str, 1, flags, &written);
  **out = '\0';
  return written;
}

int process_f(char **out, va_list *args, Flags *flags) {
  double value = va_arg(*args, double);
  char result[200];
  int idx = 0;

  int precision = (flags->precision >= 0) ? flags->precision : 6;

  double multiplier = 1.0;
  for (int i = 0; i < precision; i++) {
    multiplier *= 10.0;
  }

  double rounded = value * multiplier;
  if (rounded >= 0) {
    rounded = (long long)(rounded + 0.5);
  } else {
    rounded = (long long)(rounded - 0.5);
  }
  value = rounded / multiplier;

  if (value < 0) {
    result[idx++] = '-';
    value = -value;
  } else if (flags->plus) {
    result[idx++] = '+';
  } else if (flags->space) {
    result[idx++] = ' ';
  }

  long long int_part = (long long)value;
  double frac_part = value - int_part;

  char buf[50];
  s21_itoa(int_part, buf);
  int buf_len = s21_strlen(buf);

  for (int i = 0; i < buf_len; i++) {
    result[idx++] = buf[i];
  }

  if (precision > 0) {
    result[idx++] = '.';
    for (int i = 0; i < precision; i++) {
      frac_part *= 10;
      int digit = (int)(frac_part + 0.0001);
      result[idx++] = digit + '0';
      frac_part -= digit;
    }
  }
  result[idx] = '\0';

  int written = 0;
  apply_width_and_padding(out, result, idx, flags, &written);
  **out = '\0';
  return written;
}

char *handle_format(char *out, Flags *flags, va_list *args) {
  switch (flags->specifier) {
    case 'd':
      process_d(&out, args, flags);
      break;
    case 'u':
      process_u(&out, args, flags);
      break;
    case 's':
      process_s(&out, args, flags);
      break;
    case 'c':
      process_c(&out, args, flags);
      break;
    case 'f':
      process_f(&out, args, flags);
      break;
    case '%':
      *out++ = '%';
      *out = '\0';
      break;
  }
  return out;
}

int s21_sprintf(char *string, const char *format, ...) {
  va_list args;
  va_start(args, format);

  char *out = string;
  Flags flags;

  while (*format) {
    if (*format == '%') {
      format++;
      format = format_parser(format, &flags);
      out = handle_format(out, &flags, &args);
    } else {
      *out++ = *format;
      format++;
    }
  }
  *out = '\0';
  va_end(args);
  return out - string;
}