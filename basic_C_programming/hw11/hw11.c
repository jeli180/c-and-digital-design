#include "hw11.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the globals declared in the header
char titles[MAX_TITLES][MAX_TITLE_LENGTH];
int title_count = 0;

// Read entire XML file into a dynamically allocated string
char* read_xml_file(const char* filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;               // file open error
    }

    // Seek to end to get size
    if (fseek(fp, 0, SEEK_END) != 0) {
        fclose(fp);
        return NULL;
    }

    long size = ftell(fp);
    if (size < 0) {
        fclose(fp);
        return NULL;
    }

    // Handle empty file
    if (size == 0) {
        fclose(fp);
        char *empty = malloc(1);
        if (empty != NULL) {
            empty[0] = '\0';
        }
        return empty;
    }

    // Allocate buffer and read file
    rewind(fp);
    char *buffer = malloc((size_t)size + 1);
    if (buffer == NULL) {
        fclose(fp);
        return NULL;
    }

    size_t read_bytes = fread(buffer, 1, (size_t)size, fp);
    buffer[read_bytes] = '\0';

    fclose(fp);
    return buffer;
}

// Recursive function to find and store book titles
void find_titles_recursive(const char *xml) {
    if (xml == NULL) {
        return;
    }

    if (title_count >= MAX_TITLES) {
        return; // collection full
    }

    const char *open_tag = strstr(xml, "<title>");
    if (open_tag == NULL) {
        return; // no more titles
    }

    open_tag += strlen("<title>"); // move past "<title>"

    const char *close_tag = strstr(open_tag, "</title>");
    if (close_tag == NULL) {
        // malformed XML: no closing tag, stop gracefully
        return;
    }

    size_t len = (size_t)(close_tag - open_tag);
    if (len >= MAX_TITLE_LENGTH) {
        len = MAX_TITLE_LENGTH - 1; // truncate if needed
    }

    // Copy title into global array
    strncpy(titles[title_count], open_tag, len);
    titles[title_count][len] = '\0';
    title_count++;

    // Recurse on the rest of the string after this closing tag
    find_titles_recursive(close_tag + strlen("</title>"));
}

// Comparison function for qsort
static int compare_strings(const void *a, const void *b) {
    const char *str_a = (const char *)a;
    const char *str_b = (const char *)b;
    return strcmp(str_a, str_b); // case-sensitive
}

// Sort titles alphabetically
void sort_titles_alphabetically(void) {
    if (title_count <= 1) {
        return;
    }

    qsort(titles,
          (size_t)title_count,
          sizeof(titles[0]),
          compare_strings);
}

// Print all stored titles
void print_titles(void) {
    for (int i = 0; i < title_count; i++) {
        printf("%d. %s\n", i + 1, titles[i]);
    }
}
