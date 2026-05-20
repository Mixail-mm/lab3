#include "mycalc.h"

Node* createNode(FlightRecord data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        perror("Ошибка выделения памяти");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void appendNode(Node **head, FlightRecord data) {
    Node *newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node *temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void freeList(Node **head) {
    if (!head || !*head) return;
    Node *current = *head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

TreeNode* createTreeNode(float alt) {
    TreeNode *newNode = (TreeNode *)malloc(sizeof(TreeNode));
    if (newNode) {
        newNode->altitude = alt;
        newNode->left = newNode->right = NULL;
    }
    return newNode;
}

TreeNode* insertTree(TreeNode *root, float alt) {
    if (root == NULL) return createTreeNode(alt);
    if (alt < root->altitude) 
        root->left = insertTree(root->left, alt);
    else 
        root->right = insertTree(root->right, alt);
    return root;
}

float findMinAlt(TreeNode *root) {
    if (root == NULL) return 0.0f;
    while (root->left != NULL) root = root->left;
    return root->altitude;
}

float findMaxAlt(TreeNode *root) {
    if (root == NULL) return 0.0f;
    while (root->right != NULL) root = root->right;
    return root->altitude;
}

void freeTree(TreeNode *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}