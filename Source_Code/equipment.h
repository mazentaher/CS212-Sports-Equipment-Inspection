#pragma once
#include <iostream>
#include <string>
using namespace std;

// Binary search tree: equipment lookup, key = equipment ID
struct Equipment {
    int id;
    string name;
    string type;
    string status;   // Available, Waiting, Inspected
    Equipment* left;
    Equipment* right;
};

Equipment* root = NULL;

Equipment* newEquipment(int id, string name, string type) {
    Equipment* e = new Equipment;
    e->id = id;
    e->name = name;
    e->type = type;
    e->status = "Available";
    e->left = e->right = NULL;
    return e;
}

Equipment* insertEquipment(Equipment* node, Equipment* e) {
    if (node == NULL)
        return e;
    if (e->id < node->id)
        node->left = insertEquipment(node->left, e);
    else
        node->right = insertEquipment(node->right, e);
    return node;
}

Equipment* searchEquipment(Equipment* node, int id) {
    if (node == NULL || node->id == id)
        return node;
    if (id < node->id)
        return searchEquipment(node->left, id);
    return searchEquipment(node->right, id);
}

Equipment* getSuccessor(Equipment* curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL)
        curr = curr->left;
    return curr;
}

Equipment* delNode(Equipment* node, int id) {
    if (node == NULL)
        return node;
    if (id < node->id) {
        node->left = delNode(node->left, id);
    } else if (id > node->id) {
        node->right = delNode(node->right, id);
    } else {
        if (node->left == NULL) {            // leaf or only a right child
            Equipment* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == NULL) {           // only a left child
            Equipment* temp = node->left;
            delete node;
            return temp;
        }
        Equipment* succ = getSuccessor(node); // two children: copy the successor, then delete it
        node->id = succ->id;
        node->name = succ->name;
        node->type = succ->type;
        node->status = succ->status;
        node->right = delNode(node->right, succ->id);
    }
    return node;
}

void inorder(Equipment* node) {
    if (node == NULL)
        return;
    inorder(node->left);
    cout << node->id << " ";
    inorder(node->right);
}

void preorder(Equipment* node) {
    if (node == NULL)
        return;
    cout << node->id << " ";
    preorder(node->left);
    preorder(node->right);
}

void postorder(Equipment* node) {
    if (node == NULL)
        return;
    postorder(node->left);
    postorder(node->right);
    cout << node->id << " ";
}

int countEquipment(Equipment* node) {
    if (node == NULL)
        return 0;
    return 1 + countEquipment(node->left) + countEquipment(node->right);
}

// counts the equipment that has this status
int countStatus(Equipment* node, string status) {
    if (node == NULL)
        return 0;
    int here = (node->status == status) ? 1 : 0;
    return here + countStatus(node->left, status) + countStatus(node->right, status);
}

void printEquipment(Equipment* e) {
    cout << "  Equipment " << e->id << ": " << e->name << " | " << e->type << " | " << e->status << "\n";
}

void showInorder(Equipment* node) {
    if (node == NULL)
        return;
    showInorder(node->left);
    printEquipment(node);
    showInorder(node->right);
}

void deleteTree(Equipment* node) {
    if (node == NULL)
        return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}
