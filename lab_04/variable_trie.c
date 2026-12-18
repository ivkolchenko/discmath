#include "common.h"

struct VariableTrieNode {
    unsigned char character;
    bool has_value;
    double value;
    VariableTrieNode *child;
    VariableTrieNode *next;
};

static void free_nodes(VariableTrieNode *node) {
    while (node != NULL) {
        if (node->child != NULL) {
            // Сохраняем путь назад в next отделённого ребёнка.
            VariableTrieNode *child = node->child;
            node->child = child->next;
            child->next = node;
            node = child;
        }
        else {
            VariableTrieNode *next = node->next;
            free(node);
            node = next;
        }
    }
}

static bool insert_suffix(VariableTrieNode **link, const unsigned char *suffix, double value) {
    VariableTrieNode *first = NULL;
    VariableTrieNode **child_link = &first;
    VariableTrieNode *node;
    do {
        node = malloc(sizeof(*node));
        if (node == NULL) {
            free_nodes(first);
            return false;
        }
        *node = (VariableTrieNode){.character = *suffix++};
        *child_link = node;
        child_link = &node->child;
    } while (*suffix != '\0');

    node->has_value = true;
    node->value = value;
    *link = first;
    return true;
}

bool variable_trie_set(VariableTrie *trie, const char *name, double value) {
    if (trie == NULL || name == NULL || *name == '\0') return false;

    VariableTrieNode **link = &trie->root;
    const unsigned char *character = (const unsigned char *)name;
    for (;;) {
        while (*link != NULL && (*link)->character != *character)
            link = &(*link)->next;
        if (*link == NULL)
            return insert_suffix(link, character, value);
        if (*++character == '\0') {
            (*link)->has_value = true;
            (*link)->value = value;
            return true;
        }
        link = &(*link)->child;
    }
}

bool variable_trie_get(const VariableTrie *trie, const char *name, double *value) {
    if (trie == NULL || name == NULL || *name == '\0' || value == NULL) return false;

    const VariableTrieNode *node = trie->root;
    const unsigned char *character = (const unsigned char *)name;
    for (;;) {
        while (node != NULL && node->character != *character)
            node = node->next;
        if (node == NULL) return false;
        if (*++character == '\0') {
            if (!node->has_value) return false;
            *value = node->value;
            return true;
        }
        node = node->child;
    }
}

void variable_trie_clear(VariableTrie *trie) {
    if (trie == NULL) return;
    free_nodes(trie->root);
    trie->root = NULL;
}
