/**
 * The dictionary linked list interface.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

#include "dictionary.h"

struct dict_entry *new_entry(const char *word, const char *definition)
{
    if (strlen(word) > MAXWORDLEN) {
            printf("Warning: dropping %s"\n, word);
    }
    if (list->next == NULL) {

    }
    size++;
    return NULL; // remove this line when you start implementing
}

void free_entry(struct dict_entry *entry)
{
    /* TODO */
}

void dict_insert_sorted(struct dictionary *dict, struct dict_entry *entry)
{
    /* TODO */
}

void dict_remove_word(struct dictionary *dict, const char *word)
{
    /* TODO */
}
struct dict_entry *dict_lookup(struct dictionary *dict, const char *word)
{
    struct dict_entry *current = dict->list;
    while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                    return current;
            }
            current = current->next;
    }
    return NULL; 
}

void free_dictionary(struct dictionary *dict)
{
    /* TODO */
}

void print_dictionary(struct dictionary *dict)
{
    struct dict_entry *current = dict->list;
    while (current != NULL) {
            print_word(current);
            current = current->next;
    }
}

void print_word_list(struct dictionary *dict)
{
   struct dict_entry *current = dict->list;     
   while (current != NULL) {
           printf("%s\n", current->word);
           current = current->next;
   }
}

void print_word(struct dict_entry *entry)
{
    printf("%s\n", entry->word);
    printf("  %s\n", entry->definition);
}

struct dictionary *load_dictionary(const char *filename)
{
    FILE *fp;
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    struct dictionary *dict;
    if (!(dict = malloc(sizeof(*dict)))) {
        perror("malloc");
        return NULL;
    }

    dict->size = 0;
    dict->list = NULL;

    if (!filename) {
        return dict;
    }

    if (!(fp = fopen(filename, "r"))) {
        perror("fopen");
        return NULL;
    }

    while ((nread = getline(&line, &len, fp)) != -1) {
        char *word = strtok(line, ":");
        char *definition = strtok(NULL, "\n");
        while (*definition == ' ')
            definition++;
        struct dict_entry *entry = new_entry(word, definition);
        dict_insert_sorted(dict, entry);
    }

    free(line);
    fclose(fp);
    return dict;
}
