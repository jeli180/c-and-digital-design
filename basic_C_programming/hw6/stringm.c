/*
** -----------------------------------------------------------------
** IMPORTANT NOTE: For this assignment, you are not allowed to use
** string.h or any header file other than what is defined below
** -----------------------------------------------------------------
*/
#include "stringm.h"

/*
** strlen_m calculates the length of a string
** const char *string - string to calculate length of
** return the size of the string
**
** note: you can assume string is not NULL
*/
size_t strlen_m(const char *string)
{
    int i = 0;
    while (string[i] != 0) {
        i++;
    }
    return i;
}

/*
** strncpy_m copies n characters of string and returns it
** const char *string - string to copy
** size_t n - number of characters to copy (not including null character)
** return a copy of first n characters of string
**
** note: you can assume string is not NULL
** hint: you will need to malloc a size n + 1 string to accomodate the null character
*/
char *strncpy_m(const char *string, size_t n)
{
    char * str = malloc(sizeof(char) * (n + 1));
    for (int i = 0; i < n; i++) {
        str[i] = string[i];
    }
    str[n] = '\0';

    return str;
}

/*
** join_m joins an array of strings separated by a delimiter
** Strings strings - structure that stores an array of strings
** const char *delimiter - delimiter string which joins each string
** return the string created by joining all strings with the delimiter
**
** note: you can assume delimiter is not NULL
** hint: return NULL if strings.num_strings is 0
*/
char *join_m(Strings strings, const char *delimiter)
{
    if (strings.num_strings == 0) {
        return NULL;
    }

    int d_count = 0;
    while (delimiter[d_count] != 0) {
        d_count++;
    }

    int * len = malloc(sizeof(int) * strings.num_strings);
    if (len == NULL) {
        return NULL;
    }
    int ct;
    int total = 0;
    for (int i = 0; i < strings.num_strings; i++) {
        ct = 0;
        while (strings.strings[i][ct] != 0) {
            ct++;
        }
        len[i] = ct;
        total += ct;
    }

    char * str = malloc(sizeof(char) * (1 + total + d_count * (strings.num_strings - 1)));
    if (str == NULL) {
        free(len);
        return NULL;
    }
    int strIDX = 0;
    for (int i = 0; i < strings.num_strings; i++) {
        for (int j = 0; j < len[i]; j++) {
            str[strIDX] = strings.strings[i][j];
            strIDX++;
        }
        if (i != strings.num_strings - 1) {
            for (int k = 0; k < d_count; k++) {
                str[strIDX] = delimiter[k];
                strIDX++;
            }
        }
    }
    str[strIDX] = '\0';
    free(len);
    return str;
}

/*
** free_strings frees all allocated elements in strings
** String strings - free each string in strings.strings and strings.strings itself
*/
void free_strings(Strings strings)
{
    for (int i = 0; i < strings.num_strings; i++){
        free(strings.strings[i]);
    }
    free(strings.strings);
}

/*
** split_m splits a string at any occurence of pattern
** const char *string - string that is searched for the pattern
** const char *pattern - pattern which string should be split
** return a Strings structure which contains an array of each string
**
** note: you may assume string and pattern are not NULL
**       If pattern is "", split_m performs NO split and returns a Strings with
**       an array of one element: a malloc'd copy of 'string'
** hint 1: TA solution uses strlen_m, strstr_m, and strncpy_m
** hint 2: first calculate how many strings are needed, which is:
**         (the number of times the delimiter appears + 1)
** hint 3: when trying to store a substring, think about how the length of
**         that substring might be calculated in terms of pointer arithmetic
**         - what is the outcome of adding or subtract pointers?
** hint 3.5: strstr_m will return a pointer to the first character of the next occurence
**           or NULL if not found
** if two pattern together, string is a space, if last thing is the pattern, string is a space
*/ 
Strings split_m(const char *string, const char *pattern)
{
    const char *ptr = string;
    const char *temp;
    int ct = 0;
    
    Strings strings;
    int pattern_len = strlen_m(pattern);
    int str_len = strlen_m(string);

    if (pattern_len == 0) {
        Strings result;
        result.num_strings = 1;
        result.strings = malloc(sizeof(char*));
        result.strings[0] = strncpy_m(string, str_len);
        return result;
    }

    const char *final = string + str_len;

    while ((temp = strstr_m(ptr, pattern)) != NULL) {
        ptr = temp + pattern_len;
        ct++; //num commas
    }
    ptr = string;
    strings.num_strings = ct + 1;

    strings.strings = malloc(sizeof(char*) * (ct + 1));
    if (strings.strings == NULL) {
        Strings result = { .num_strings = 0, .strings = NULL };
        return result;
    }

    size_t frag_len;
    int i;
    for (i = 0; i < ct; i++) { //fill all strings but the last 
        temp = strstr_m(ptr, pattern);
        if (temp == ptr) {
            strings.strings[i] = malloc(sizeof(char));
            strings.strings[i][0] = '\0';
        } else {
            frag_len = temp - ptr;
            strings.strings[i] = strncpy_m(ptr, frag_len);
        }
        ptr = temp + pattern_len;
    }

    if (ptr == final) {
        strings.strings[i] = malloc(sizeof(char));
        strings.strings[i][0] = '\0';
    } else {
        frag_len = final - ptr;
        strings.strings[i] = strncpy_m(ptr, frag_len);
    }
    return strings;
}


/*
** find_and_replace_all_m finds each occurence of the pattern in the string and replaces it
** const char *string - string to search through
** const char *pattern - pattern to search for in the string
** const char *replacement - replacement string for each occurence of the pattern in the string
** return a string in which every occurence of pattern is replaced replacement
**
** note: you may assume string, pattern, and replacement are all not NULL
**       If pattern is "", return a malloc'd copy of 'string' unchanged (no insertions of 'replacement').
** hint: there are two main ways of implementing this function, one involves many lines, one involves four
*/
char *find_and_replace_all_m(const char *string, const char *pattern, const char *replacement)
{
    Strings strings = split_m(string, pattern);
    char * str = join_m(strings, replacement);
    free_strings(strings);
    return str;
}

/*
** The strstr function is implemented for you to use -- DO NOT MODIFY
** If you are curious about the algorithm used, look up the Knuth-Morris-Pratt (KMP)
** algorithm that can find a substring inside another string 'blazingly fast'
*/
const char *strstr_m(const char *haystack, const char *needle)
{
    size_t haystack_len = 0, needle_len = 0;
    for (const char *h = haystack; *h; h++)
        haystack_len++;
    for (const char *n = needle; *n; n++)
        needle_len++;

    if (needle_len > haystack_len)
        return NULL;

    char *lps_str = malloc(haystack_len + needle_len + 1);
    size_t i = 0;
    for (const char *n = needle; *n; n++, i++)
        lps_str[i] = *n;
    lps_str[i++] = '\1';
    for (const char *h = haystack; *h; h++, i++)
        lps_str[i] = *h;

    int *lps_arr = calloc((haystack_len + needle_len + 1), sizeof *lps_arr);
    size_t l = 0, r = 1;
    bool success = false;

    while (r < haystack_len + needle_len + 1)
    {
        if (lps_str[l] == lps_str[r])
        {
            l++;
            lps_arr[r] = l;
            r++;
        }
        else if (l)
            l = lps_arr[l - 1];
        else
        {
            lps_arr[r] = 0;
            r++;
        }

        if (l == needle_len)
        {
            success = true;
            break;
        }
    }

    free(lps_arr);
    free(lps_str);
    if (success)
        return haystack + (r - l - needle_len - 1);
    return NULL;
}
