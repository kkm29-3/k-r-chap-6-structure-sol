#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HASHSIZE 101
#define MAXWORD 100
struct nlist {
    struct nlist *next;
    char *name;
    char *defn;
};
static struct nlist *hashtab[HASHSIZE];

 unsigned hash(char *s)
 {
 unsigned hashval;
 for (hashval = 0; *s != '\0'; s++)
 hashval = *s + 31 * hashval;
 return hashval % HASHSIZE;
 }

struct nlist *lookup(char *s) {
struct nlist *np;
for (np = hashtab[hash(s)]; np; np = np->next)
    if (strcmp(np->name, s) == 0)
        return np;
return NULL;
}

struct nlist *install(char *name, char *defn)
 {
 struct nlist *np;
 unsigned hashval;
 if ((np = lookup(name)) == NULL) { /* not found */
 np = (struct nlist *) malloc(sizeof(*np));
 if (np == NULL || (np->name = strdup(name)) == NULL)
 return NULL;
 hashval = hash(name);
 np->next = hashtab[hashval];
 hashtab[hashval] = np;
 } else /* already there */
 free((void *) np->defn); /*free previous defn */
 if ((np->defn = strdup(defn)) == NULL)
 return NULL;
 return np;
 }

int main(void) {
    int c;
    char word[MAXWORD];
    int i;
    struct nlist *np;

    while ((c = getchar()) != EOF) {

        /* handle #define */
        if (c == '#') {
            scanf("%s", word);
            if (strcmp(word, "define") == 0) {
                char name[MAXWORD], defn[MAXWORD];
                scanf("%s %s", name, defn);
                install(name, defn);

                /* skip rest of line */
                while ((c = getchar()) != '\n' && c != EOF)
                    ;
            }
            continue;
        }

        /* handle identifiers */
        if (isalpha(c)) {
            i = 0;
            word[i++] = c;

            while (isalnum(c = getchar()))
                word[i++] = c;

            word[i] = '\0';
            ungetc(c, stdin);

            if ((np = lookup(word)) != NULL)
                printf("%s", np->defn);
            else
                printf("%s", word);
        }
        else {
            putchar(c);   /* preserve formatting */
        }
    }
    return 0;
}