#include <check.h>
// #include <limits.h>
// #include <math.h>
#include <stdio.h>
#include <string.h>
// #include <wchar.h>

#include "../src/s_string.h"

/////////////////////////////
///// s_strerror TESTS ///
///////////////////////////
START_TEST(errors_usual) {
  char *message_my;
  char *message_orig;
  for (int errnum = 0; errnum < ERRLISTSIZE; ++errnum) {
    message_my = s_strerror(errnum);
    message_orig = strerror(errnum);
    ck_assert_str_eq(message_my, message_orig);
  }
}
END_TEST

START_TEST(errors_unknown) {
  char *message_my;
  char *message_orig;
  message_my = s_strerror(1000);
  message_orig = strerror(1000);
  ck_assert_str_eq(message_my, message_orig);
}
END_TEST

/////////////////////////////
///// s_strpbrk TESTS ////
///////////////////////////
START_TEST(strpbrk_usual) {
  char s1[] = "Some text, containig word hello.";
  char s2[] = "egg";
  ck_assert_str_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_empty_search) {
  char s1[] = "Some text";
  char s2[] = "";
  ck_assert_ptr_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_empty_string) {
  char s1[] = "";
  char s2[] = "abc";
  ck_assert_ptr_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_both_empty) {
  char s1[] = "";
  char s2[] = "";
  ck_assert_ptr_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_no_match) {
  char s1[] = "Hello world";
  char s2[] = "xyz";
  ck_assert_ptr_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_first_char_match) {
  char s1[] = "Hello world";
  char s2[] = "H";
  ck_assert_str_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_middle_match) {
  char s1[] = "Hello world";
  char s2[] = "o";
  ck_assert_str_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_multiple_chars) {
  char s1[] = "Hello world";
  char s2[] = "dw";
  ck_assert_str_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_with_spaces) {
  char s1[] = "Hello world";
  char s2[] = " ";
  ck_assert_str_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_special_chars) {
  char s1[] = "Hello, world!";
  char s2[] = ",!";
  ck_assert_str_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_numbers) {
  char s1[] = "test123string";
  char s2[] = "321";
  ck_assert_str_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_null_chars) {
  char s1[] = "Hello\0world";
  char s2[] = "w";
  ck_assert_ptr_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

START_TEST(strpbrk_duplicate_chars) {
  char s1[] = "Hello world";
  char s2[] = "lll";
  ck_assert_str_eq(s_strpbrk(s1, s2), strpbrk(s1, s2));
}
END_TEST

/////////////////////////////
///// s_strrchr TESTS ////
///////////////////////////
START_TEST(strrchr_usual) {
  char str[] = "Text, which contains words such as apple banana arbuz";
  char c = 'b';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_first_char) {
  char str[] = "Hello world";
  char c = 'H';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_last_char) {
  char str[] = "Hello world";
  char c = 'd';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_middle_char) {
  char str[] = "Hello world";
  char c = 'o';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_multiple_occurrences) {
  char str[] = "Hello world, welcome to programming";
  char c = 'o';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_not_found) {
  char str[] = "Hello world";
  char c = 'z';
  ck_assert_ptr_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_empty_string) {
  char str[] = "";
  char c = 'a';
  ck_assert_ptr_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_null_byte) {
  char str[] = "Hello world";
  char c = '\0';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_null_byte_empty) {
  char str[] = "";
  char c = '\0';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_special_chars) {
  char str[] = "Hello, world!\n\t";
  char c = '\t';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_numbers) {
  char str[] = "test123456789";
  char c = '5';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_negative_char) {
  char str[] = "Hello world";
  int c = -1;
  ck_assert_ptr_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_large_char) {
  char str[] = "Hello world";
  int c = 300;
  ck_assert_ptr_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_space) {
  char str[] = "Hello world with spaces";
  char c = ' ';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_single_char_string) {
  char str[] = "A";
  char c = 'A';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_single_char_not_found) {
  char str[] = "A";
  char c = 'B';
  ck_assert_ptr_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_duplicate_chars) {
  char str[] = "aaaabbbccccddddd";
  char c = 'b';
  ck_assert_str_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

START_TEST(strrchr_embedded_null) {
  char str[] = "Hello\0world";
  char c = 'w';
  ck_assert_ptr_eq(s_strrchr(str, c), strrchr(str, c));
}
END_TEST

/////////////////////////////
///// s_strstr TESTS ////
///////////////////////////
START_TEST(str_search_usual) {
  char str[] = "Main string containing substring";
  char substr[] = "sub";
  ck_assert_str_eq(s_strstr(str, substr), strstr(str, substr));
}
END_TEST

START_TEST(str_search_nomatch) {
  char str[] = "Main string not containing substring";
  char substr[] = "qqq";
  ck_assert_ptr_eq(s_strstr(str, substr), strstr(str, substr));
}
END_TEST

START_TEST(str_search_first) {
  char str[] = "Main string not containing substring";
  char substr[] = "Main";
  ck_assert_str_eq(s_strstr(str, substr), strstr(str, substr));
}
END_TEST

START_TEST(str_search_last) {
  char str[] = "Main string not containing substring";
  char substr[] = "substring";
  ck_assert_str_eq(s_strstr(str, substr), strstr(str, substr));
}
END_TEST

START_TEST(str_search_equal_strs) {
  char str[] = "Identical strings";
  char substr[] = "Identical strings";
  ck_assert_str_eq(s_strstr(str, substr), strstr(str, substr));
}
END_TEST

START_TEST(str_search_zero_1) {
  char str[] = "Some string";
  char substr[] = "";
  ck_assert_str_eq(s_strstr(str, substr), strstr(str, substr));
}
END_TEST

START_TEST(str_search_zero_2) {
  char str[] = "";
  char substr[] = "Some string";
  ck_assert_ptr_eq(s_strstr(str, substr), strstr(str, substr));
}
END_TEST

START_TEST(str_search_both_empty) {
  char str[] = "";
  char substr[] = "";
  ck_assert_ptr_eq(s_strstr(str, substr), strstr(str, substr));
}
END_TEST

/////////////////////////////
///// s_strncpy TESTS ////
///////////////////////////
START_TEST(copy_usual) {
  char *src = "Some text to copy";
  char dest_my[20] = {'\0'};
  char dest_orig[20] = {'\0'};
  char *result_my = s_strncpy(dest_my, src, 20);
  char *result_orig = strncpy(dest_orig, src, 20);
  ck_assert_str_eq(result_my, result_orig);
}
END_TEST

START_TEST(copy_not_fit) {
  char *src = "Something to copy";
  char dest_my[5] = {'\0'};
  char dest_orig[5] = {'\0'};
  char *result_my = s_strncpy(dest_my, src, 4);
  char *result_orig = strncpy(dest_orig, src, 4);
  ck_assert_str_eq(result_my, result_orig);
}
END_TEST

START_TEST(copy_zero_src) {
  char *src = "";
  char dest_my[5] = {'\0'};
  char dest_orig[5] = {'\0'};
  char *result_my = s_strncpy(dest_my, src, 4);
  char *result_orig = strncpy(dest_orig, src, 4);
  ck_assert_str_eq(result_my, result_orig);
}
END_TEST

/////////////////////////////
///// s_strlen TESTS /////
///////////////////////////
START_TEST(length_usual) {
  char s[] = "Not empty string";
  ck_assert_uint_eq(s_strlen(s), strlen(s));
}
END_TEST

START_TEST(length_zero) {
  char s[] = "";
  ck_assert_uint_eq(s_strlen(s), strlen(s));
}
END_TEST

START_TEST(length_unusual) {
  char s[] = "Symbol '\0' between text";
  ck_assert_uint_eq(s_strlen(s), strlen(s));
}
END_TEST

/////////////////////////////
///// s_strtok TESTS /////
///////////////////////////
START_TEST(test_simple_delim) {
  char str1[] = "apple pear plum";
  char str2[] = "apple pear plum";
  char *token_my;
  char *token_orig;

  token_my = s_strtok(str1, " ");
  token_orig = strtok(str2, " ");
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, " ");
  token_orig = strtok(S_NULL, " ");
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, " ");
  token_orig = strtok(S_NULL, " ");
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, " ");
  token_orig = strtok(S_NULL, " ");
  ck_assert_ptr_eq(token_my, token_orig);
}
END_TEST

START_TEST(test_multiple_delim) {
  char str1[] = ",apple,,pear,,,plum,";
  char str2[] = ",apple,,pear,,,plum,";
  char *token_my;
  char *token_orig;

  token_my = s_strtok(str1, ",");
  token_orig = strtok(str2, ",");
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, ",");
  token_orig = strtok(S_NULL, ",");
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, ",");
  token_orig = strtok(S_NULL, ",");
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, ",");
  token_orig = strtok(S_NULL, ",");
  ck_assert_ptr_eq(token_my, token_orig);
}
END_TEST

START_TEST(test_different_delim) {
  char str1[] = "apple,pear;plum-+peach";
  char str2[] = "apple,pear;plum-+peach";
  const char delim[] = ",;-+";
  char *token_my;
  char *token_orig;

  token_my = s_strtok(str1, delim);
  token_orig = strtok(str2, delim);
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, delim);
  token_orig = strtok(S_NULL, delim);
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, delim);
  token_orig = strtok(S_NULL, delim);
  ck_assert_str_eq(token_my, token_orig);

  token_my = s_strtok(S_NULL, delim);
  token_orig = strtok(S_NULL, delim);
  ck_assert_str_eq(token_my, token_orig);
}
END_TEST

START_TEST(test_empty_string_delim) {
  char str1[] = "";
  char str2[] = "";
  char *token_my;
  char *token_orig;

  token_my = s_strtok(str1, " ");
  token_orig = strtok(str2, " ");
  ck_assert_ptr_eq(token_my, token_orig);
}
END_TEST

START_TEST(test_only_delim) {
  char str1[] = ",;-+";
  char str2[] = ",;-+";
  const char delim[] = ",;-+";
  char *token_my;
  char *token_orig;

  token_my = s_strtok(str1, delim);
  token_orig = s_strtok(str2, delim);

  ck_assert_ptr_eq(token_my, token_orig);
}
END_TEST

/////////////////////////////
///// s_strchr TESTS /////
///////////////////////////
START_TEST(test_simple_strchr) {
  char str[] = "apple,pear;plum-+peach";
  char c = 'r';

  char *result_my = s_strchr(str, c);
  char *result_orig = strchr(str, c);
  ck_assert_str_eq(result_my, result_orig);
}
END_TEST

START_TEST(test_start_strchr) {
  char str[] = "apple,pear;plum-+peach";
  char c = 'a';

  char *result_my = s_strchr(str, c);
  char *result_orig = strchr(str, c);
  ck_assert_str_eq(result_my, result_orig);
}
END_TEST

START_TEST(test_register_strchr) {
  char str[] = "apple,pear;plum-+peach";
  char c = 'A';

  char *result_my = s_strchr(str, c);
  char *result_orig = strchr(str, c);
  ck_assert_ptr_eq(result_my, result_orig);
}
END_TEST

START_TEST(test_space_strchr) {
  char str[] = "apple,pe ar;plum-+peach";
  char c = ' ';

  char *result_my = s_strchr(str, c);
  char *result_orig = strchr(str, c);
  ck_assert_str_eq(result_my, result_orig);
}
END_TEST

START_TEST(test_multiple_strchr) {
  char str[] = "apple,pear;plum-+peach";
  char c = 'e';

  char *result_my = s_strchr(str, c);
  char *result_orig = strchr(str, c);
  ck_assert_str_eq(result_my, result_orig);
}
END_TEST

START_TEST(test_end_string_strchr) {
  char str[] = "apple,pear;plum-+peach";
  char c = '\0';

  char *result_my = s_strchr(str, c);
  char *result_orig = strchr(str, c);
  ck_assert_str_eq(result_my, result_orig);
}
END_TEST

START_TEST(test_no_strchr) {
  char str[] = "apple,pear;plum-+peach";
  char c = 'v';

  char *result_my = s_strchr(str, c);
  char *result_orig = strchr(str, c);
  ck_assert_ptr_eq(result_my, result_orig);
}
END_TEST

START_TEST(test_empty_string_strchr) {
  char str[] = "";
  char c = 'v';

  char *result_my = s_strchr(str, c);
  char *result_orig = strchr(str, c);
  ck_assert_ptr_eq(result_my, result_orig);
}
END_TEST

/////////////////////////////
///// s_strcspn TESTS ////
///////////////////////////
START_TEST(empty_str_1) {
  char str1[] = "";
  char str2[] = "";
  ck_assert_uint_eq(s_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(empty_str_2) {
  char str1[] = "";
  char str2[] = "Non-empy string";
  ck_assert_uint_eq(s_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(empty_str_3) {
  char str1[] = "Non-empy string";
  char str2[] = "";
  ck_assert_uint_eq(s_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(match) {
  char str1[] = "Hello world";
  char str2[] = "w";
  ck_assert_uint_eq(s_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(nomatch) {
  char str1[] = "Hello world";
  char str2[] = "*";
  ck_assert_uint_eq(s_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(match_first) {
  char str1[] = "Hello world";
  char str2[] = "H";
  ck_assert_uint_eq(s_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(match_last) {
  char str1[] = "Hello world";
  char str2[] = "d";
  ck_assert_uint_eq(s_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

START_TEST(not_only_one_match) {
  char str1[] = "Hello world";
  char str2[] = "o";
  ck_assert_uint_eq(s_strcspn(str1, str2), strcspn(str1, str2));
}
END_TEST

/////////////////////////////
///// s_memchr TESTS /////
///////////////////////////
START_TEST(test_memchr_1) {
  const char *test = "Hello, world";
  const void *result = s_memchr(test, 'o', 5);
  const void *expected = memchr(test, 'o', 5);

  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_2) {
  const char *test = "Hello, world";
  const void *result = s_memchr(test, 'H', 2);
  const void *expected = memchr(test, 'H', 2);

  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_3) {
  const char *test = "Hello, world";
  const void *result = s_memchr(test, 'x', 12);
  const void *expected = memchr(test, 'x', 12);

  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_4) {
  const char *test = "Hello, world";
  const void *result = s_memchr(test, '\0', 12);
  const void *expected = memchr(test, '\0', 12);

  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_5) {
  const char *test = "Hello, world";
  const void *result = s_memchr(test, 'o', 0);
  const void *expected = memchr(test, 'o', 0);

  ck_assert_ptr_eq(result, expected);
}
END_TEST

START_TEST(test_memchr_6) {
  const char *test = "Hello, world";
  const void *result = s_memchr(test, 'o', 2);
  const void *expected = memchr(test, 'o', 2);

  ck_assert_ptr_eq(result, expected);
}

/////////////////////////////
///// s_memcmp TESTS /////
///////////////////////////
START_TEST(test_memcmp_1) {
  const char *test = "Hello, world";
  int result = s_memcmp(test, "Hello", 5);

  ck_assert_int_eq(result, memcmp(test, "Hello", 5));
}
END_TEST

START_TEST(test_memcmp_2) {
  const char *test = "Hello, world";
  int result = s_memcmp(test, "HelLo", 5);

  ck_assert_int_eq(result, memcmp(test, "HelLo", 5));
}
END_TEST

START_TEST(test_memcmp_3) {
  const char *test = "Hello, world";
  int result = s_memcmp(test, "world", 5);

  ck_assert_int_eq(result, memcmp(test, "world", 5));
}
END_TEST

START_TEST(test_memcmp_4) {
  const char *test = "Hello, world";
  int result = s_memcmp(test, "llo", 3);

  ck_assert_int_eq(result, memcmp(test, "llo", 3));
}
END_TEST

START_TEST(test_memcmp_5) {
  const char *test = "Hello, world";
  int result = s_memcmp(test, "Hello", 5);

  ck_assert_int_eq(result, memcmp(test, "Hello", 5));
}
END_TEST

START_TEST(test_memcmp_6) {
  const char *test = "Hello";
  int result = s_memcmp(test, "world", 0);

  ck_assert_int_eq(result, memcmp(test, "world", 0));
}
END_TEST

START_TEST(test_memcmp_7) {
  const char *test = NULL;
  int result = s_memcmp(test, "world", 0);

  ck_assert_int_eq(result, memcmp(test, "world", 0));
}
END_TEST

START_TEST(test_memcmp_8) {
  const char *test = "Hel\0lo";
  int result = s_memcmp(test, "Hel\0oo", 7);

  ck_assert_int_eq(result, memcmp(test, "Hel\0oo", 7));
}
END_TEST

/////////////////////////////
///// s_memcpy TESTS /////
///////////////////////////
START_TEST(test_memcpy_1) {
  char src[] = "Hello, world";
  char dest[20] = {0};
  s_memcpy(dest, src, strlen(src) + 1);
  ck_assert_str_eq(dest, memcpy(dest, src, strlen(src) + 1));
}

START_TEST(test_memcpy_2) {
  char src[] = "Hello, world";
  char dest[20] = {0};
  char dest1[20] = {0};
  s_memcpy(dest, src, 4);
  ck_assert_str_eq(dest, memcpy(dest1, src, 4));
}
END_TEST

START_TEST(test_memcpy_3) {
  char src[] = "Hello, world";
  char dest[20] = {0};
  char dest1[20] = {0};
  s_memcpy(dest, src, 0);
  ck_assert_str_eq(dest, memcpy(dest1, src, 0));
}
END_TEST

START_TEST(test_memcpy_4) {
  char src[] = "Hello, world";
  char dest[20] = "abc";
  char dest1[20] = "abc";
  s_memcpy(dest, src, 3);
  ck_assert_str_eq(dest, memcpy(dest1, src, 3));
}
END_TEST

START_TEST(test_memcpy_5) {
  char src[] = "Hello, world";
  char dest[20] = "abcdef";
  char dest1[20] = "abcdef";
  s_memcpy(dest, src, 3);
  ck_assert_str_eq(dest, memcpy(dest1, src, 3));
}
END_TEST

START_TEST(test_memcpy_6) {
  unsigned char src[] = {1, 2, 3, 4, 5};
  unsigned char dest[4] = {0};
  unsigned char dest1[4] = {0};
  s_memcpy(dest, src, 4);
  ck_assert_mem_eq(dest, memcpy(dest1, src, 4), 4);
}
END_TEST

/////////////////////////////
///// s_memset TESTS /////
///////////////////////////
START_TEST(test_memset_1) {
  char str[] = "Hello";
  char str1[] = "Hello";
  s_memset(str, 'c', 4);
  memset(str1, 'c', 4);
  ck_assert_str_eq(str, str1);
}
END_TEST

START_TEST(test_memset_2) {
  char str[] = "Eeee";
  char str1[] = "Eeee";
  s_memset(str, 'e', 4);
  memset(str1, 'e', 4);
  ck_assert_str_eq(str, str1);
}
END_TEST

START_TEST(test_memset_3) {
  char str[6] = "Hello";
  char str1[6] = "Hello";
  s_memset(str, 0, 6);
  memset(str1, 0, 6);
  ck_assert_int_eq(memcmp(str, str1, 6), 0);
  ck_assert_str_eq(str, "");
}
END_TEST

START_TEST(test_memset_4) {
  unsigned char str[4] = {0};
  unsigned char str1[4] = {0};
  s_memset(str, 255, 4);
  memset(str1, 255, 4);
  ck_assert_int_eq(memcmp(str, str1, 4), 0);
}
END_TEST

START_TEST(test_memset_5) {
  unsigned char str[3] = {0};
  unsigned char str1[3] = {0};
  s_memset(str, -1, 3);
  memset(str1, -1, 3);
  ck_assert_int_eq(memcmp(str, str1, 3), 0);
}
END_TEST

START_TEST(test_memset_6) {
  char buf[10] = "initial";
  void *result = s_memset(buf, 'A', 5);
  ck_assert_ptr_eq(result, buf);
}
END_TEST

/////////////////////////////
///// s_strncat TESTS ////
///////////////////////////
START_TEST(test_strncat_1) {
  const char *src = "world";
  char dest[20] = "Hello";
  char dest1[20] = "Hello";
  s_strncat(dest, src, 5);
  strncat(dest1, src, 5);
  ck_assert_str_eq(dest, dest1);
}
END_TEST

START_TEST(test_strncat_2) {
  const char *src = "world";
  char dest[20] = "Hello";
  char dest1[20] = "Hello";
  s_strncat(dest, src, 0);
  strncat(dest1, src, 0);
  ck_assert_str_eq(dest, dest1);
}
END_TEST

START_TEST(test_strncat_3) {
  const char *src = "world";
  char dest[12] = "Hello";
  char dest1[12] = "Hello";
  s_strncat(dest, src, 5);
  strncat(dest1, src, 5);
  ck_assert_str_eq(dest, dest1);
}
END_TEST

START_TEST(test_strncat_4) {
  char dest[20] = "";
  char dest1[20] = "";
  const char *src = "Hello";
  s_strncat(dest, src, 3);
  strncat(dest1, src, 3);
  ck_assert_str_eq(dest, dest1);
}
END_TEST

START_TEST(test_strncat_5) {
  char dest[20] = "Start";
  char dest2[20] = "Start";
  char src[] = {'a', 'b', '\0', 'c', 'd'};
  s_strncat(dest, src, 5);
  strncat(dest2, src, 5);
  ck_assert_str_eq(dest, dest2);
}
END_TEST

START_TEST(test_strncat_6) {
  char dest[20] = "Hi";
  char dest1[20] = "Hi";
  const char *src = "abc";

  s_strncat(dest, src, 10);
  strncat(dest1, src, 10);
  ck_assert_str_eq(dest, dest1);
}
END_TEST

START_TEST(test_strncat_7) {
  char dest[20] = "Hello";
  char dest1[20] = "Hello";
  const char *src = "";

  s_strncat(dest, src, 5);
  strncat(dest1, src, 5);
  ck_assert_str_eq(dest, dest1);
}
END_TEST

START_TEST(test_strncat_8) {
  char dest[20] = "Hello";
  const char *src = " World";
  char *result = s_strncat(dest, src, 6);
  ck_assert_ptr_eq(result, dest);
}
END_TEST

/////////////////////////////
///// s_strncmp TESTS ////
///////////////////////////
START_TEST(test_strncmp_1) {
  const char str1[] = "Hello";
  const char str2[] = "Hello";
  ck_assert_int_eq(s_strncmp(str1, str2, 5), strncmp(str1, str2, 5));
}
END_TEST

START_TEST(test_strncmp_2) {
  const char str1[] = "Hello";
  const char str2[] = "world";
  ck_assert_int_eq(s_strncmp(str1, str2, 5), strncmp(str1, str2, 5));
}
END_TEST

START_TEST(test_strncmp_3) {
  const char str1[] = "Hello";
  const char str2[] = "hello";
  ck_assert_int_eq(s_strncmp(str1, str2, 5), strncmp(str1, str2, 5));
}
END_TEST

START_TEST(test_strncmp_4) {
  const char str1[] = "";
  const char str2[] = "";
  ck_assert_int_eq(s_strncmp(str1, str2, 0), strncmp(str1, str2, 0));
}
END_TEST

START_TEST(test_strncmp_5) {
  const char str1[] = "Hello";
  const char str2[] = "world";
  ck_assert_int_eq(s_strncmp(str1, str2, 0), strncmp(str1, str2, 0));
}
END_TEST

START_TEST(test_strncmp_6) {
  const char str1[] = "Hello";
  const char str2[] = "world";
  ck_assert_int_eq(s_strncmp(str1, str2, 10), strncmp(str1, str2, 10));
}
END_TEST

START_TEST(test_strncmp_7) {
  const char str1[] = "Hello";
  const char str2[] = "Hello, world";
  ck_assert_int_eq(s_strncmp(str1, str2, 6), strncmp(str1, str2, 6));
}
END_TEST

START_TEST(test_strncmp_8) {
  const char str1[] = "Hello";
  const char str2[] = "HellO";
  ck_assert_int_eq(s_strncmp(str1, str2, 5), strncmp(str1, str2, 5));
}
END_TEST

START_TEST(test_strncmp_9) {
  const char *str1 = "Hello";
  const char *str2 = "Hello";
  ck_assert_int_eq(s_strncmp(str1, str2, 6), strncmp(str1, str2, 6));
}
END_TEST

Suite *str_proc_func_suite() {
  Suite *s;
  s = suite_create("Text proccessing functions tests");

  TCase *tc_s_strchr = tcase_create("s_strchr");
  tcase_add_test(tc_s_strchr, test_simple_strchr);
  tcase_add_test(tc_s_strchr, test_start_strchr);
  tcase_add_test(tc_s_strchr, test_register_strchr);
  tcase_add_test(tc_s_strchr, test_space_strchr);
  tcase_add_test(tc_s_strchr, test_multiple_strchr);
  tcase_add_test(tc_s_strchr, test_end_string_strchr);
  tcase_add_test(tc_s_strchr, test_no_strchr);
  tcase_add_test(tc_s_strchr, test_empty_string_strchr);
  suite_add_tcase(s, tc_s_strchr);

  TCase *tc_s_strcspn = tcase_create("s_strcspn");
  tcase_add_test(tc_s_strcspn, empty_str_1);
  tcase_add_test(tc_s_strcspn, empty_str_2);
  tcase_add_test(tc_s_strcspn, empty_str_3);
  tcase_add_test(tc_s_strcspn, match);
  tcase_add_test(tc_s_strcspn, nomatch);
  tcase_add_test(tc_s_strcspn, match_first);
  tcase_add_test(tc_s_strcspn, match_last);
  tcase_add_test(tc_s_strcspn, not_only_one_match);
  suite_add_tcase(s, tc_s_strcspn);

  TCase *tc_s_strtok = tcase_create("s_strtok");
  tcase_add_test(tc_s_strtok, test_simple_delim);
  tcase_add_test(tc_s_strtok, test_multiple_delim);
  tcase_add_test(tc_s_strtok, test_different_delim);
  tcase_add_test(tc_s_strtok, test_empty_string_delim);
  tcase_add_test(tc_s_strtok, test_only_delim);
  suite_add_tcase(s, tc_s_strtok);

  TCase *tc_s_strncpy = tcase_create("s_strncpy");
  tcase_add_test(tc_s_strncpy, copy_usual);
  tcase_add_test(tc_s_strncpy, copy_not_fit);
  tcase_add_test(tc_s_strncpy, copy_zero_src);
  suite_add_tcase(s, tc_s_strncpy);

  TCase *tc_s_strlen = tcase_create("s_strlen");
  tcase_add_test(tc_s_strlen, length_usual);
  tcase_add_test(tc_s_strlen, length_zero);
  tcase_add_test(tc_s_strlen, length_unusual);
  suite_add_tcase(s, tc_s_strlen);

  TCase *tc_s_strstr = tcase_create("s_strstr");
  tcase_add_test(tc_s_strstr, str_search_usual);
  tcase_add_test(tc_s_strstr, str_search_nomatch);
  tcase_add_test(tc_s_strstr, str_search_first);
  tcase_add_test(tc_s_strstr, str_search_last);
  tcase_add_test(tc_s_strstr, str_search_equal_strs);
  tcase_add_test(tc_s_strstr, str_search_zero_1);
  tcase_add_test(tc_s_strstr, str_search_zero_2);
  tcase_add_test(tc_s_strstr, str_search_both_empty);
  suite_add_tcase(s, tc_s_strstr);

  TCase *tc_s_strcchr = tcase_create("s_strcchr");
  tcase_add_test(tc_s_strcchr, strrchr_usual);
  tcase_add_test(tc_s_strcchr, strrchr_first_char);
  tcase_add_test(tc_s_strcchr, strrchr_last_char);
  tcase_add_test(tc_s_strcchr, strrchr_middle_char);
  tcase_add_test(tc_s_strcchr, strrchr_multiple_occurrences);
  tcase_add_test(tc_s_strcchr, strrchr_not_found);
  tcase_add_test(tc_s_strcchr, strrchr_empty_string);
  tcase_add_test(tc_s_strcchr, strrchr_null_byte);
  tcase_add_test(tc_s_strcchr, strrchr_null_byte_empty);
  tcase_add_test(tc_s_strcchr, strrchr_special_chars);
  tcase_add_test(tc_s_strcchr, strrchr_numbers);
  tcase_add_test(tc_s_strcchr, strrchr_negative_char);
  tcase_add_test(tc_s_strcchr, strrchr_large_char);
  tcase_add_test(tc_s_strcchr, strrchr_space);
  tcase_add_test(tc_s_strcchr, strrchr_single_char_string);
  tcase_add_test(tc_s_strcchr, strrchr_single_char_not_found);
  tcase_add_test(tc_s_strcchr, strrchr_duplicate_chars);
  tcase_add_test(tc_s_strcchr, strrchr_embedded_null);
  suite_add_tcase(s, tc_s_strcchr);

  TCase *tc_s_strpbrk = tcase_create("s_strpbrk");
  tcase_add_test(tc_s_strpbrk, strpbrk_usual);
  tcase_add_test(tc_s_strpbrk, strpbrk_empty_search);
  tcase_add_test(tc_s_strpbrk, strpbrk_empty_string);
  tcase_add_test(tc_s_strpbrk, strpbrk_both_empty);
  tcase_add_test(tc_s_strpbrk, strpbrk_no_match);
  tcase_add_test(tc_s_strpbrk, strpbrk_first_char_match);
  tcase_add_test(tc_s_strpbrk, strpbrk_middle_match);
  tcase_add_test(tc_s_strpbrk, strpbrk_multiple_chars);
  tcase_add_test(tc_s_strpbrk, strpbrk_with_spaces);
  tcase_add_test(tc_s_strpbrk, strpbrk_special_chars);
  tcase_add_test(tc_s_strpbrk, strpbrk_numbers);
  tcase_add_test(tc_s_strpbrk, strpbrk_null_chars);
  tcase_add_test(tc_s_strpbrk, strpbrk_duplicate_chars);
  suite_add_tcase(s, tc_s_strpbrk);

  TCase *tc_s_strerror = tcase_create("s_strerror");
  tcase_add_test(tc_s_strerror, errors_usual);
  tcase_add_test(tc_s_strerror, errors_unknown);
  suite_add_tcase(s, tc_s_strerror);

  TCase *tc_s_memchr = tcase_create("s_memchr");
  tcase_add_test(tc_s_memchr, test_memchr_1);
  tcase_add_test(tc_s_memchr, test_memchr_2);
  tcase_add_test(tc_s_memchr, test_memchr_3);
  tcase_add_test(tc_s_memchr, test_memchr_4);
  tcase_add_test(tc_s_memchr, test_memchr_5);
  tcase_add_test(tc_s_memchr, test_memchr_6);
  suite_add_tcase(s, tc_s_memchr);

  TCase *tc_s_memcmp = tcase_create("s_memcmp");
  tcase_add_test(tc_s_memcmp, test_memcmp_1);
  tcase_add_test(tc_s_memcmp, test_memcmp_2);
  tcase_add_test(tc_s_memcmp, test_memcmp_3);
  tcase_add_test(tc_s_memcmp, test_memcmp_4);
  tcase_add_test(tc_s_memcmp, test_memcmp_5);
  tcase_add_test(tc_s_memcmp, test_memcmp_6);
  tcase_add_test(tc_s_memcmp, test_memcmp_7);
  tcase_add_test(tc_s_memcmp, test_memcmp_8);
  suite_add_tcase(s, tc_s_memcmp);

  TCase *tc_s_memcpy = tcase_create("s_memcpy");
  tcase_add_test(tc_s_memcpy, test_memcpy_1);
  tcase_add_test(tc_s_memcpy, test_memcpy_2);
  tcase_add_test(tc_s_memcpy, test_memcpy_3);
  tcase_add_test(tc_s_memcpy, test_memcpy_4);
  tcase_add_test(tc_s_memcpy, test_memcpy_5);
  tcase_add_test(tc_s_memcpy, test_memcpy_6);
  suite_add_tcase(s, tc_s_memcpy);

  TCase *tc_s_memset = tcase_create("s_memset");
  tcase_add_test(tc_s_memset, test_memset_1);
  tcase_add_test(tc_s_memset, test_memset_2);
  tcase_add_test(tc_s_memset, test_memset_3);
  tcase_add_test(tc_s_memset, test_memset_4);
  tcase_add_test(tc_s_memset, test_memset_5);
  tcase_add_test(tc_s_memset, test_memset_6);
  suite_add_tcase(s, tc_s_memset);

  TCase *tc_s_strncat = tcase_create("s_strncat");
  tcase_add_test(tc_s_strncat, test_strncat_1);
  tcase_add_test(tc_s_strncat, test_strncat_2);
  tcase_add_test(tc_s_strncat, test_strncat_3);
  tcase_add_test(tc_s_strncat, test_strncat_4);
  tcase_add_test(tc_s_strncat, test_strncat_5);
  tcase_add_test(tc_s_strncat, test_strncat_6);
  tcase_add_test(tc_s_strncat, test_strncat_7);
  tcase_add_test(tc_s_strncat, test_strncat_8);
  suite_add_tcase(s, tc_s_strncat);

  TCase *tc_s_strncmp = tcase_create("s_strncmp");
  tcase_add_test(tc_s_strncmp, test_strncmp_1);
  tcase_add_test(tc_s_strncmp, test_strncmp_2);
  tcase_add_test(tc_s_strncmp, test_strncmp_3);
  tcase_add_test(tc_s_strncmp, test_strncmp_4);
  tcase_add_test(tc_s_strncmp, test_strncmp_5);
  tcase_add_test(tc_s_strncmp, test_strncmp_6);
  tcase_add_test(tc_s_strncmp, test_strncmp_7);
  tcase_add_test(tc_s_strncmp, test_strncmp_8);
  tcase_add_test(tc_s_strncmp, test_strncmp_9);
  suite_add_tcase(s, tc_s_strncmp);

  return s;
}

int main(void) {
  int number_failed;
  SRunner *sr;

  sr = srunner_create(str_proc_func_suite());
  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  printf("=== TEST STRING PROCESSING FUNCTIONS SUMMARY ===\n");
  printf("Failed tests: %d\n\n", number_failed);

  return (number_failed == 0) ? 0 : 1;
}