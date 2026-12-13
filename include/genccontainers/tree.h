/*
 * tree.h - generic binary search tree (unbalanced) for C, built with macros.
 *
 * Quick Usage:
 *     TREE_DEFINE(int, IntTree, IntNode)     (no trailing semicolon)
 *
 *     static int cmp_int(const int *a, const int *b)
 *     {
 *         return (*a > *b) - (*a < *b);
 *     }
 *
 *     static void print_int(const int *a)
 *     {
 *         printf("%d", *a);
 *     }
 *
 *     IntTree t;
 *     IntTree_init(&t);
 *     IntTree_insert(&t, 42, cmp_int);
 *     int *found = IntTree_find(&t, 42, cmp_int);
 *     IntTree_print_inorder(&t, print_int);
 *     IntTree_deinit(&t);
 *
 * Notes:
 *     - TreeName is the tree type and function prefix. NodeName is the node
 *       type. Both must be unique.
 *     - compare must return a negative value if a < b, zero if a == b and a
 *       positive value if a > b. Pass the same ordering to every call on a
 *       given tree.
 *     - TreeName_insert returns TREE_INSERTED, TREE_DUPLICATE or
 *       TREE_NO_MEMORY. On the last two the tree is left unchanged.
 *     - TreeName_find returns a pointer to the stored value, or NULL if there
 *       is none. The pointer is valid until TreeName_deinit. Do not change the
 *       value in a way that affects its ordering.
 *     - The number of values stored is in the len field.
 *     - The print functions write to stdout, put ", " between values and end
 *       with a newline. print_value should print only the value itself.
 *     - T must be assignable. Function pointer types need a typedef first and
 *       arrays must be wrapped in a struct.
 *     - The tree never frees what the values point to.
 *     - The tree does not rebalance. Inserting already sorted data makes it a
 *       linked list, so insert and find become O(n), and the recursive print
 *       and deinit functions may overflow the stack on large trees.
 *     - Removing single values is not supported yet.
 *     - Memory comes from malloc and free.
 *     - Call TREE_DEFINE once per type per translation unit.
 *     - Requires C99 or later.
 */

#ifndef GENCCONTAINERS_TREE_H
#define GENCCONTAINERS_TREE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * Tree insertion results.
 */
typedef enum {
    TREE_INSERTED,
    TREE_DUPLICATE,
    TREE_NO_MEMORY
} TreeInsertResult;

/*
 * TREE_DEFINE(T, TreeName, NodeName)
 *
 * T        = element type
 * TreeName = generated tree type and function prefix
 * NodeName = generated node type
 *
 * The comparison function must return:
 *   negative if a < b
 *   zero     if a == b
 *   positive if a > b
 *
 * The print function receives a pointer to the value.
 *
 * Example:
 *   TREE_DEFINE(int, IntTree, IntNode)
 *
 *   Generates:
 *     IntTree
 *     IntNode
 *     IntTree_init()
 *     IntTree_insert()
 *     IntTree_find()
 *     IntTree_print_inorder()
 *     IntTree_print_preorder()
 *     IntTree_print_postorder()
 *     IntTree_deinit()
 */

#define TREE_DEFINE(T, TreeName, NodeName)                                     \
                                                                               \
    /* Node structure */                                                       \
    typedef struct NodeName {                                                  \
        T value;                                                               \
        struct NodeName *left;                                                 \
        struct NodeName *right;                                                \
    } NodeName;                                                                \
                                                                               \
    /* Tree structure */                                                       \
    typedef struct TreeName {                                                  \
        NodeName *root;                                                        \
        size_t len;                                                            \
    } TreeName;                                                                \
                                                                               \
    /* Initialize an empty tree */                                             \
    static inline void TreeName##_init(TreeName *tree)                         \
    {                                                                          \
        tree->root = NULL;                                                     \
        tree->len = 0;                                                         \
    }                                                                          \
                                                                               \
    /* Allocate and initialize a node */                                       \
    static inline NodeName *TreeName##_create_node(T value)                    \
    {                                                                          \
        NodeName *node = malloc(sizeof(*node));                                \
                                                                               \
        if (node == NULL) {                                                    \
            return NULL;                                                       \
        }                                                                      \
                                                                               \
        node->value = value;                                                   \
        node->left = NULL;                                                     \
        node->right = NULL;                                                    \
                                                                               \
        return node;                                                           \
    }                                                                          \
                                                                               \
    /* Insert a value into the tree */                                         \
    static inline TreeInsertResult TreeName##_insert(                          \
        TreeName *tree, T value, int (*compare)(const T *, const T *))         \
    {                                                                          \
        NodeName **link = &tree->root;                                         \
                                                                               \
        while (*link != NULL) {                                                \
            int result = compare(&value, &(*link)->value);                     \
                                                                               \
            if (result == 0) {                                                 \
                return TREE_DUPLICATE;                                         \
            }                                                                  \
                                                                               \
            if (result < 0) {                                                  \
                link = &(*link)->left;                                         \
            } else {                                                           \
                link = &(*link)->right;                                        \
            }                                                                  \
        }                                                                      \
                                                                               \
        NodeName *node = TreeName##_create_node(value);                        \
                                                                               \
        if (node == NULL) {                                                    \
            return TREE_NO_MEMORY;                                             \
        }                                                                      \
                                                                               \
        *link = node;                                                          \
        tree->len++;                                                           \
                                                                               \
        return TREE_INSERTED;                                                  \
    }                                                                          \
                                                                               \
    /* Find a value and return a pointer to it */                              \
    static inline T *TreeName##_find(TreeName *tree, T value,                  \
                                     int (*compare)(const T *, const T *))     \
    {                                                                          \
        NodeName *node = tree->root;                                           \
                                                                               \
        while (node != NULL) {                                                 \
            int result = compare(&value, &node->value);                        \
                                                                               \
            if (result == 0) {                                                 \
                return &node->value;                                           \
            }                                                                  \
                                                                               \
            if (result < 0) {                                                  \
                node = node->left;                                             \
            } else {                                                           \
                node = node->right;                                            \
            }                                                                  \
        }                                                                      \
                                                                               \
        return NULL;                                                           \
    }                                                                          \
                                                                               \
    /* Inorder traversal: left, root, right */                                 \
    static inline void TreeName##_print_inorder_node(                          \
        const NodeName *node, void (*print_value)(const T *), bool *first)     \
    {                                                                          \
        if (node == NULL) {                                                    \
            return;                                                            \
        }                                                                      \
                                                                               \
        TreeName##_print_inorder_node(node->left, print_value, first);         \
                                                                               \
        if (!*first) {                                                         \
            printf(", ");                                                      \
        }                                                                      \
                                                                               \
        print_value(&node->value);                                             \
        *first = false;                                                        \
                                                                               \
        TreeName##_print_inorder_node(node->right, print_value, first);        \
    }                                                                          \
                                                                               \
    static inline void TreeName##_print_inorder(                               \
        const TreeName *tree, void (*print_value)(const T *))                  \
    {                                                                          \
        bool first = true;                                                     \
                                                                               \
        TreeName##_print_inorder_node(tree->root, print_value, &first);        \
                                                                               \
        printf("\n");                                                          \
    }                                                                          \
                                                                               \
    /* Preorder traversal: root, left, right */                                \
    static inline void TreeName##_print_preorder_node(                         \
        const NodeName *node, void (*print_value)(const T *), bool *first)     \
    {                                                                          \
        if (node == NULL) {                                                    \
            return;                                                            \
        }                                                                      \
                                                                               \
        if (!*first) {                                                         \
            printf(", ");                                                      \
        }                                                                      \
                                                                               \
        print_value(&node->value);                                             \
        *first = false;                                                        \
                                                                               \
        TreeName##_print_preorder_node(node->left, print_value, first);        \
                                                                               \
        TreeName##_print_preorder_node(node->right, print_value, first);       \
    }                                                                          \
                                                                               \
    static inline void TreeName##_print_preorder(                              \
        const TreeName *tree, void (*print_value)(const T *))                  \
    {                                                                          \
        bool first = true;                                                     \
                                                                               \
        TreeName##_print_preorder_node(tree->root, print_value, &first);       \
                                                                               \
        printf("\n");                                                          \
    }                                                                          \
                                                                               \
    /* Postorder traversal: left, right, root */                               \
    static inline void TreeName##_print_postorder_node(                        \
        const NodeName *node, void (*print_value)(const T *), bool *first)     \
    {                                                                          \
        if (node == NULL) {                                                    \
            return;                                                            \
        }                                                                      \
                                                                               \
        TreeName##_print_postorder_node(node->left, print_value, first);       \
                                                                               \
        TreeName##_print_postorder_node(node->right, print_value, first);      \
                                                                               \
        if (!*first) {                                                         \
            printf(", ");                                                      \
        }                                                                      \
                                                                               \
        print_value(&node->value);                                             \
        *first = false;                                                        \
    }                                                                          \
                                                                               \
    static inline void TreeName##_print_postorder(                             \
        const TreeName *tree, void (*print_value)(const T *))                  \
    {                                                                          \
        bool first = true;                                                     \
                                                                               \
        TreeName##_print_postorder_node(tree->root, print_value, &first);      \
                                                                               \
        printf("\n");                                                          \
    }                                                                          \
                                                                               \
    /* Recursively free every node */                                          \
    static inline void TreeName##_destroy_nodes(NodeName *node)                \
    {                                                                          \
        if (node == NULL) {                                                    \
            return;                                                            \
        }                                                                      \
                                                                               \
        TreeName##_destroy_nodes(node->left);                                  \
        TreeName##_destroy_nodes(node->right);                                 \
                                                                               \
        free(node);                                                            \
    }                                                                          \
                                                                               \
    /* Free the tree and reset it */                                           \
    static inline void TreeName##_deinit(TreeName *tree)                       \
    {                                                                          \
        TreeName##_destroy_nodes(tree->root);                                  \
        TreeName##_init(tree);                                                 \
    }

#endif
