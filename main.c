#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    int key;
    int height;
    struct Node *left;
    struct Node *right;
};

int height(struct Node *node) {
    if (node == NULL) {
        return 0;
    }
    return node->height;
}

void update_height(struct Node *node) {
    int left = height(node->left);
    int right = height(node->right);
    if (left > right) {
        node->height = left + 1;
    } else {
        node->height = right + 1;
    }
}

int balance_factor(struct Node *node) {
    return height(node->left) - height(node->right);
}

struct Node *rotate_right(struct Node *node) {
    struct Node *left = node->left;
    node->left = left->right;
    left->right = node;
    update_height(node);
    update_height(left);
    return left;
}

struct Node *rotate_left(struct Node *node) {
    struct Node *right = node->right;
    node->right = right->left;
    right->left = node;
    update_height(node);
    update_height(right);
    return right;
}

struct Node *balance(struct Node *node) {
    update_height(node);
    if (balance_factor(node) > 1) {
        if (balance_factor(node->left) < 0) {
            node->left = rotate_left(node->left);
        }
        return rotate_right(node);
    }
    if (balance_factor(node) < -1) {
        if (balance_factor(node->right) > 0) {
            node->right = rotate_right(node->right);
        }
        return rotate_left(node);
    }
    return node;
}

struct Node *insert(struct Node *node, int key) {
    if (node == NULL) {
        node = malloc(sizeof(struct Node));
        if (node == NULL) {
            return NULL;
        }
        node->key = key;
        node->height = 1;
        node->left = NULL;
        node->right = NULL;
        return node;
    }
    if (key < node->key) {
        node->left = insert(node->left, key);
    } else if (key > node->key) {
        node->right = insert(node->right, key);
    } else {
        return node;
    }
    return balance(node);
}

struct Node *delete(struct Node *node, int key) {
    if (node == NULL) {
        return NULL;
    }
    if (key < node->key) {
        node->left = delete(node->left, key);
    } else if (key > node->key) {
        node->right = delete(node->right, key);
    } else {
        if (node->left == NULL) {
            struct Node *right = node->right;
            free(node);
            return right;
        }
        if (node->right == NULL) {
            struct Node *left = node->left;
            free(node);
            return left;
        }
        struct Node *min = node->right;
        while (min->left != NULL) {
            min = min->left;
        }
        node->key = min->key;
        node->right = delete(node->right, min->key);
    }
    return balance(node);
}

int exists(struct Node *node, int key) {
    while (node != NULL) {
        if (key == node->key) {
            return 1;
        } else if (key < node->key) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return 0;
}

struct Node *next(struct Node *node, int key) {
    struct Node *result = NULL;
    while (node != NULL) {
        if (node->key > key) {
            result = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return result;
}

struct Node *prev(struct Node *node, int key) {
    struct Node *result = NULL;
    while (node != NULL) {
        if (node->key < key) {
            result = node;
            node = node->right;
        } else {
            node = node->left;
        }
    }
    return result;
}

void print_result(struct Node *node) {
    if (node == NULL) {
        printf("none\n");
    } else {
        printf("%d\n", node->key);
    }
}

void destroy(struct Node *node) {
    if (node != NULL) {
        destroy(node->left);
        destroy(node->right);
        free(node);
    }
}

int main(void) {
    struct Node *root = NULL;
    char command[20];
    int key;
    while (scanf("%19s%d", command, &key) == 2) {
        if (strcmp(command, "INSERT") == 0) {
            root = insert(root, key);
        } else if (strcmp(command, "DELETE") == 0) {
            root = delete(root, key);
        } else if (strcmp(command, "EXISTS") == 0) {
            if (exists(root, key)) {
                printf("true\n");
            } else {
                printf("false\n");
            }
        } else if (strcmp(command, "NEXT") == 0) {
            print_result(next(root, key));
        } else if (strcmp(command, "PREV") == 0) {
            print_result(prev(root, key));
        }
    }
    destroy(root);
    return 0;
}
