#ifndef MYCALC_H
#define MYCALC_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t timestamp_ms;
    float lat_rad;
    float lon_rad;
    float alt_m;
} FlightRecord;

typedef struct Node {
    FlightRecord data;
    struct Node *next;
} Node;

Node* createNode(FlightRecord data);
void appendNode(Node **head, FlightRecord data);
void freeList(Node **head);

typedef struct TreeNode {
    float altitude;
    struct TreeNode *left, *right;
} TreeNode;

TreeNode* createTreeNode(float alt);
TreeNode* insertTree(TreeNode *root, float alt);
float findMinAlt(TreeNode *root);
float findMaxAlt(TreeNode *root);
void freeTree(TreeNode *root);

#endif