#include "dsa.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static ListNode *list(const int *a, size_t n) {
    ListNode dummy = {0, NULL}, *tail = &dummy;
    for (size_t i = 0; i < n; ++i) {
        tail->next = malloc(sizeof *tail);
        assert(tail->next);
        tail = tail->next;
        tail->val = a[i];
        tail->next = NULL;
    }
    return dummy.next;
}

static void check_list(ListNode *head, const int *a, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        assert(head && head->val == a[i]);
        head = head->next;
    }
    assert(!head);
}

static void check_array(const int *actual, size_t count, const int *expected, size_t n) {
    assert(count == n);
    if (n) assert(actual && memcmp(actual, expected, n * sizeof *actual) == 0);
}

static void check_inorder(const TreeNode *root, const int *expected, size_t n) {
    size_t count;
    int *actual = inorder_traversal(root, &count);
    check_array(actual, count, expected, n);
    free(actual);
}

int main(void) {
    /* 1 and 2: brackets and longest valid parentheses. */
    assert(is_valid("()[]{}") && is_valid("([])") && is_valid(""));
    assert(!is_valid("(]") && !is_valid("([)]") && !is_valid("]"));
    assert(longest_valid_parentheses("(()") == 2);
    assert(longest_valid_parentheses(")()())") == 4);
    assert(longest_valid_parentheses("") == 0);
    assert(longest_valid_parentheses("()(())") == 6);

    /* 3 and 4: merge and pair swaps. */
    const int a[] = {1, 2, 4}, b[] = {1, 3, 4}, merged[] = {1, 1, 2, 3, 4, 4};
    ListNode *head = merge_two_lists(list(a, 3), list(b, 3));
    check_list(head, merged, 6);
    free_list(head);
    assert(!merge_two_lists(NULL, NULL));
    const int four[] = {1, 2, 3, 4}, swapped[] = {2, 1, 4, 3};
    head = swap_pairs(list(four, 4));
    check_list(head, swapped, 4);
    free_list(head);
    assert(!swap_pairs(NULL));

    /* 6 and 7: rotation and duplicate removal. */
    const int five[] = {1, 2, 3, 4, 5}, rotated[] = {4, 5, 1, 2, 3};
    head = rotate_right(list(five, 5), 2);
    check_list(head, rotated, 5);
    free_list(head);
    const int three[] = {0, 1, 2}, rotated3[] = {2, 0, 1};
    head = rotate_right(list(three, 3), 4);
    check_list(head, rotated3, 3);
    free_list(head);
    const int duplicates[] = {1, 1, 2, 3, 3}, unique[] = {1, 2, 3};
    head = delete_duplicates(list(duplicates, 5));
    check_list(head, unique, 3);
    free_list(head);
    assert(!delete_duplicates(NULL));

    /* 8: inorder traversal and count of unique BSTs. */
    TreeNode three_node = {3, NULL, NULL}, two_node = {2, &three_node, NULL};
    TreeNode root = {1, NULL, &two_node};
    const int inorder[] = {1, 3, 2};
    check_inorder(&root, inorder, 3);
    check_inorder(NULL, NULL, 0);
    assert(num_trees(1) == 1 && num_trees(3) == 5 && num_trees(19) == UINT64_C(1767263190));

    /* 9: generated trees have the expected count and inorder values. */
    size_t count;
    TreeNode **trees = generate_trees(3, &count);
    const int bst_values[] = {1, 2, 3};
    assert(count == 5);
    for (size_t i = 0; i < count; ++i) {
        check_inorder(trees[i], bst_values, 3);
        for (size_t j = 0; j < i; ++j) assert(!is_same_tree(trees[i], trees[j]));
    }
    free_trees(trees, count);
    trees = generate_trees(8, &count);
    assert(count == 1430);
    free_trees(trees, count);

    /* 10 and 11: mirror symmetry and equality. */
    TreeNode l3 = {3, NULL, NULL}, r3 = {3, NULL, NULL};
    TreeNode l2 = {2, &l3, NULL}, r2 = {2, NULL, &r3};
    TreeNode symmetric = {1, &l2, &r2};
    assert(is_symmetric(&symmetric) && is_symmetric(NULL));
    assert(!is_same_tree(&l2, &r2));
    assert(is_same_tree(&symmetric, &symmetric));
    r2.right = NULL;
    assert(!is_symmetric(&symmetric));

    /* 12: recover a BST with nonadjacent swapped values. */
    TreeNode bad_left = {1, NULL, NULL}, bad_inner = {2, NULL, NULL};
    TreeNode bad_right = {4, &bad_inner, NULL}, bad_root = {3, &bad_left, &bad_right};
    recover_tree(&bad_root);
    const int recovered[] = {1, 2, 3, 4};
    check_inorder(&bad_root, recovered, 4);
    assert(bad_root.val == 2 && bad_inner.val == 3);

    /* 13: level order. */
    size_t levels, *sizes;
    int **rows = level_order(&root, &levels, &sizes);
    assert(levels == 3 && sizes[0] == 1 && sizes[1] == 1 && sizes[2] == 1);
    assert(rows[0][0] == 1 && rows[1][0] == 2 && rows[2][0] == 3);
    free_levels(rows, levels, sizes);
    rows = level_order(NULL, &levels, &sizes);
    assert(!rows && !levels && !sizes);

    /* 14 and 15: sliding windows. */
    const int nums[] = {1, 3, -1, -3, 5, 3, 6, 7}, maxima[] = {3, 3, 5, 5, 6, 7};
    int *out = max_sliding_window(nums, 8, 3, &count);
    check_array(out, count, maxima, 6);
    free(out);
    out = max_sliding_window(nums, 8, 0, &count);
    assert(!out && count == 0);
    const int limit1[] = {8, 2, 4, 7}, limit2[] = {10, 1, 2, 4, 7, 2};
    const int limit3[] = {4, 2, 2, 2, 4, 4, 2, 2};
    assert(longest_subarray(limit1, 4, 4) == 2);
    assert(longest_subarray(limit2, 6, 5) == 4);
    assert(longest_subarray(limit3, 8, 0) == 3);
    assert(longest_subarray(NULL, 0, 0) == 0);
    puts("All assignment tests passed.");
    return 0;
}
