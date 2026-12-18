#ifndef DSA_H
#define DSA_H

#include <stddef.h>
#include <stdint.h>

typedef struct ListNode {
    int val;
    struct ListNode *next;
} ListNode;

typedef struct TreeNode {
    int val;
    struct TreeNode *left, *right;
} TreeNode;

/* Returned arrays and generated trees are owned by the caller. */
int is_valid(const char *s);
size_t longest_valid_parentheses(const char *s);
ListNode *merge_two_lists(ListNode *a, ListNode *b);
ListNode *swap_pairs(ListNode *head);
ListNode *rotate_right(ListNode *head, uint64_t k);
ListNode *delete_duplicates(ListNode *head);
int *inorder_traversal(const TreeNode *root, size_t *count);
uint64_t num_trees(unsigned n); /* Assignment constraint: n <= 19. */
TreeNode **generate_trees(unsigned n, size_t *count); /* Assignment constraint: n <= 8. */
int is_symmetric(const TreeNode *root);
int is_same_tree(const TreeNode *p, const TreeNode *q);
void recover_tree(TreeNode *root);
int **level_order(const TreeNode *root, size_t *levels, size_t **sizes);
int *max_sliding_window(const int *nums, size_t n, size_t k, size_t *count);
size_t longest_subarray(const int *nums, size_t n, int64_t limit);

/* Free nodes allocated by the caller or returned by generate_trees. */
void free_list(ListNode *head);
void free_tree(TreeNode *root);
void free_trees(TreeNode **trees, size_t count);
void free_levels(int **rows, size_t levels, size_t *sizes);

#endif
