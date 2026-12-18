#include "dsa.h"

#include <stdlib.h>
#include <string.h>

/* Allocation failures terminate the program. Empty results use NULL. */
static void *allocate(size_t bytes) {
    void *p = malloc(bytes ? bytes : 1);
    if (!p) abort();
    return p;
}

int is_valid(const char *s) {
    size_t n = strlen(s), top = 0;
    char *stack = allocate(n);
    int valid = 1;
    for (size_t i = 0; i < n; ++i) {
        char c = s[i], expected = 0;
        if (c == '(' || c == '[' || c == '{') {
            stack[top++] = c;
            continue;
        }
        if (c == ')') expected = '(';
        else if (c == ']') expected = '[';
        else if (c == '}') expected = '{';
        if (!expected || top == 0 || stack[--top] != expected) {
            valid = 0;
            break;
        }
    }
    free(stack);
    return valid && top == 0;
}

size_t longest_valid_parentheses(const char *s) {
    size_t n = strlen(s), top = 0, best = 0;
    /* Store positions plus one, with zero representing the initial boundary. */
    size_t *stack = allocate((n + 1) * sizeof *stack);
    stack[top++] = 0;
    for (size_t i = 0; i < n; ++i) {
        if (s[i] == '(') {
            stack[top++] = i + 1;
        } else {
            --top;
            if (top == 0) stack[top++] = i + 1;
            else if (i + 1 - stack[top - 1] > best) best = i + 1 - stack[top - 1];
        }
    }
    free(stack);
    return best;
}

ListNode *merge_two_lists(ListNode *a, ListNode *b) {
    ListNode dummy = {0, NULL}, *tail = &dummy;
    while (a && b) {
        if (a->val <= b->val) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

ListNode *swap_pairs(ListNode *head) {
    ListNode dummy = {0, head}, *prev = &dummy;
    while (prev->next && prev->next->next) {
        ListNode *a = prev->next, *b = a->next;
        a->next = b->next;
        b->next = a;
        prev->next = b;
        prev = a;
    }
    return dummy.next;
}

ListNode *rotate_right(ListNode *head, uint64_t k) {
    if (!head || !head->next || !k) return head;
    size_t length = 1;
    ListNode *tail = head;
    while (tail->next) {
        tail = tail->next;
        ++length;
    }
    size_t shift = (size_t)(k % length);
    if (!shift) return head;
    ListNode *new_tail = head;
    for (size_t i = 0; i < length - shift - 1; ++i) new_tail = new_tail->next;
    ListNode *new_head = new_tail->next;
    new_tail->next = NULL;
    tail->next = head;
    return new_head;
}

ListNode *delete_duplicates(ListNode *head) {
    ListNode *node = head;
    while (node && node->next) {
        if (node->val == node->next->val) {
            ListNode *duplicate = node->next;
            node->next = duplicate->next;
            free(duplicate);
        } else {
            node = node->next;
        }
    }
    return head;
}

static size_t tree_size(const TreeNode *root) {
    return root ? 1 + tree_size(root->left) + tree_size(root->right) : 0;
}

static void inorder_fill(const TreeNode *root, int *out, size_t *index) {
    if (!root) return;
    inorder_fill(root->left, out, index);
    out[(*index)++] = root->val;
    inorder_fill(root->right, out, index);
}

int *inorder_traversal(const TreeNode *root, size_t *count) {
    *count = tree_size(root);
    if (!*count) return NULL;
    int *out = allocate(*count * sizeof *out);
    size_t index = 0;
    inorder_fill(root, out, &index);
    return out;
}

uint64_t num_trees(unsigned n) {
    if (n > 19) return 0;
    uint64_t dp[20] = {1};
    for (unsigned size = 1; size <= n; ++size)
        for (unsigned left = 0; left < size; ++left)
            dp[size] += dp[left] * dp[size - 1 - left];
    return dp[n];
}

void free_tree(TreeNode *root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

static TreeNode *clone_tree(const TreeNode *root) {
    if (!root) return NULL;
    TreeNode *copy = allocate(sizeof *copy);
    copy->val = root->val;
    copy->left = clone_tree(root->left);
    copy->right = clone_tree(root->right);
    return copy;
}

void free_trees(TreeNode **trees, size_t count) {
    for (size_t i = 0; i < count; ++i) free_tree(trees[i]);
    free(trees);
}

/* The empty interval contributes one NULL subtree to each combination. */
static TreeNode **build_trees(int lo, int hi, size_t *count) {
    if (lo > hi) {
        TreeNode **empty = allocate(sizeof *empty);
        empty[0] = NULL;
        *count = 1;
        return empty;
    }
    *count = (size_t)num_trees((unsigned)(hi - lo + 1));
    TreeNode **out = allocate(*count * sizeof *out);
    size_t index = 0;
    for (int value = lo; value <= hi; ++value) {
        size_t nl, nr;
        TreeNode **left = build_trees(lo, value - 1, &nl);
        TreeNode **right = build_trees(value + 1, hi, &nr);
        for (size_t i = 0; i < nl; ++i) {
            for (size_t j = 0; j < nr; ++j) {
                TreeNode *root = allocate(sizeof *root);
                root->val = value;
                root->left = clone_tree(left[i]);
                root->right = clone_tree(right[j]);
                out[index++] = root;
            }
        }
        free_trees(left, nl);
        free_trees(right, nr);
    }
    return out;
}

TreeNode **generate_trees(unsigned n, size_t *count) {
    *count = 0;
    if (!n || n > 8) return NULL;
    return build_trees(1, (int)n, count);
}

static int mirror(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
}

int is_symmetric(const TreeNode *root) {
    return !root || mirror(root->left, root->right);
}

int is_same_tree(const TreeNode *p, const TreeNode *q) {
    if (!p || !q) return p == q;
    return p->val == q->val && is_same_tree(p->left, q->left)
           && is_same_tree(p->right, q->right);
}

static void find_swapped(TreeNode *root, TreeNode **previous,
                         TreeNode **first, TreeNode **second) {
    if (!root) return;
    find_swapped(root->left, previous, first, second);
    if (*previous && (*previous)->val > root->val) {
        if (!*first) *first = *previous;
        *second = root;
    }
    *previous = root;
    find_swapped(root->right, previous, first, second);
}

void recover_tree(TreeNode *root) {
    TreeNode *previous = NULL, *first = NULL, *second = NULL;
    find_swapped(root, &previous, &first, &second);
    if (first && second) {
        int temp = first->val;
        first->val = second->val;
        second->val = temp;
    }
}

int **level_order(const TreeNode *root, size_t *levels, size_t **sizes) {
    *levels = 0;
    *sizes = NULL;
    if (!root) return NULL;
    size_t n = tree_size(root), front = 0, back = 0;
    const TreeNode **queue = allocate(n * sizeof *queue);
    int **rows = allocate(n * sizeof *rows);
    *sizes = allocate(n * sizeof **sizes);
    queue[back++] = root;
    while (front < back) {
        size_t width = back - front;
        int *row = allocate(width * sizeof *row);
        rows[*levels] = row;
        (*sizes)[(*levels)++] = width;
        for (size_t i = 0; i < width; ++i) {
            const TreeNode *node = queue[front++];
            row[i] = node->val;
            if (node->left) queue[back++] = node->left;
            if (node->right) queue[back++] = node->right;
        }
    }
    free(queue);
    return rows;
}

void free_levels(int **rows, size_t levels, size_t *sizes) {
    for (size_t i = 0; i < levels; ++i) free(rows[i]);
    free(rows);
    free(sizes);
}

int *max_sliding_window(const int *nums, size_t n, size_t k, size_t *count) {
    *count = 0;
    if (!k || k > n) return NULL;
    size_t *queue = allocate(n * sizeof *queue), front = 0, back = 0;
    *count = n - k + 1;
    int *out = allocate(*count * sizeof *out);
    for (size_t i = 0; i < n; ++i) {
        while (front < back && i >= k && queue[front] <= i - k) ++front;
        while (front < back && nums[queue[back - 1]] <= nums[i]) --back;
        queue[back++] = i;
        if (i >= k - 1) out[i - (k - 1)] = nums[queue[front]];
    }
    free(queue);
    return out;
}

size_t longest_subarray(const int *nums, size_t n, int64_t limit) {
    if (!n || limit < 0) return 0;
    size_t *maxq = allocate(n * sizeof *maxq), *minq = allocate(n * sizeof *minq);
    size_t mf = 0, mb = 0, nf = 0, nb = 0, left = 0, best = 0;
    for (size_t right = 0; right < n; ++right) {
        while (mf < mb && nums[maxq[mb - 1]] <= nums[right]) --mb;
        while (nf < nb && nums[minq[nb - 1]] >= nums[right]) --nb;
        maxq[mb++] = right;
        minq[nb++] = right;
        while ((int64_t)nums[maxq[mf]] - (int64_t)nums[minq[nf]] > limit) {
            if (maxq[mf] == left) ++mf;
            if (minq[nf] == left) ++nf;
            ++left;
        }
        if (right - left + 1 > best) best = right - left + 1;
    }
    free(maxq);
    free(minq);
    return best;
}

void free_list(ListNode *head) {
    while (head) {
        ListNode *next = head->next;
        free(head);
        head = next;
    }
}
