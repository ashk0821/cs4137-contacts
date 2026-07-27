/*
 * Team members:
 * - Aashir Khan (ak5445)
 * - Ayal Yakobe (amy2127)
 * - Leen Alshorafa (laa2202)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_LENGTH    26
#define OPERATION_BUF_SIZE  7   /* fits 'search' + '\0' */
#define NAME_BUF_SIZE      22

typedef struct node {
    int prefix_count;
    struct node *children[ALPHABET_LENGTH + 1];  /* +1 for end-of-string marker */
} trie_node;

/* calloc zeroes prefix_count and every children[] slot to NULL. */
static trie_node *create_node(void) {
    trie_node *node = calloc(1, sizeof(trie_node));
    if (node == NULL) {
        fprintf(stderr, "Fatal: out of memory\n");
        exit(EXIT_FAILURE);
    }
    return node;
}

/* Walk/create the path for `name`, bumping prefix_count on each node
 * along the way, then set the end-of-string marker on the final node.
 * Marker is only allocated if missing, so duplicate adds don't leak. */
static void insert(trie_node *root, const char *name) {
    trie_node *curr = root;

    for (int i = 0; name[i] != '\0'; i++) {
        int idx = name[i] - 'a';

        if (curr->children[idx] == NULL) {
            curr->children[idx] = create_node();
        }
        curr = curr->children[idx];
        curr->prefix_count++;
    }

    if (curr->children[ALPHABET_LENGTH] == NULL) {
        curr->children[ALPHABET_LENGTH] = create_node();
    }
}

/* Walk `partial`'s letters; a missing child means no contact has this
 * prefix (0). Otherwise the landed node's prefix_count is the answer. */
static int find_partial(trie_node *root, const char *partial) {
    trie_node *curr = root;

    for (int i = 0; partial[i] != '\0'; i++) {
        int idx = partial[i] - 'a';

        if (curr->children[idx] == NULL) {
            return 0;
        }
        curr = curr->children[idx];
    }

    return curr->prefix_count;
}

/* Walk `word`'s letters; a broken path means "no". Otherwise the
 * result depends on the end-of-string marker, not just reachability --
 * the node may only be a prefix of some longer contact. */
static int search_word(trie_node *root, const char *word) {
    trie_node *curr = root;

    for (int i = 0; word[i] != '\0'; i++) {
        int idx = word[i] - 'a';

        if (curr->children[idx] == NULL) {
            return 0;
        }
        curr = curr->children[idx];
    }

    return curr->children[ALPHABET_LENGTH] != NULL;
}

/* Post-order: free all children (including the marker slot) before
 * freeing `node` itself, so no pointer is read after being freed. */
static void free_trie(trie_node *node) {
    if (node == NULL) {
        return;
    }

    for (int i = 0; i < ALPHABET_LENGTH + 1; i++) {
        free_trie(node->children[i]);
    }

    free(node);
}

int main(void) {
    /* Buffer stdout so that up to 10^5 printf calls stay fast. */
    setvbuf(stdout, NULL, _IOFBF, 1 << 16);

    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }

    trie_node *root = create_node();

    char operation[OPERATION_BUF_SIZE];
    char name[NAME_BUF_SIZE];

    /* Field widths match the buffer sizes so scanf never overflows. */
    for (int i = 0; i < n; i++) {
        if (scanf("%6s %21s", operation, name) != 2) {
            break;
        }

        if (strcmp(operation, "add") == 0) {
            insert(root, name);
        } else if (strcmp(operation, "find") == 0) {
            printf("%d\n", find_partial(root, name));
        } else { /* "search" */
            printf(search_word(root, name) ? "yes\n" : "no\n");
        }
    }

    free_trie(root);
    return 0;
}
