#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// 🔹 створення вузла
Node* createNode(int value) {
    Node* node = new Node;
    node->data = value;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

// 🔹 створення бінарного дерева
Node* createBinaryTree(int n) {
    if (n <= 0) return nullptr;

    int value;
    cout << "Введіть значення: ";
    cin >> value;

    Node* root = createNode(value);

    int leftCount = n / 2;
    int rightCount = n - leftCount - 1;

    root->left = createBinaryTree(leftCount);
    root->right = createBinaryTree(rightCount);

    return root;
}

// 🔹 вставка в BST
Node* insertBST(Node* root, int value) {
    if (!root) return createNode(value);

    if (value < root->data)
        root->left = insertBST(root->left, value);
    else
        root->right = insertBST(root->right, value);

    return root;
}

// 🔹 створення BST
Node* createBST(int n) {
    Node* root = nullptr;
    for (int i = 0; i < n; i++) {
        int x;
        cout << "Введіть елемент: ";
        cin >> x;
        root = insertBST(root, x);
    }
    return root;
}

// 🔹 вивід з виділенням
void printTree(Node* root, int level = 0) {
    if (!root) return;

    printTree(root->right, level + 1);

    for (int i = 0; i < level; i++) cout << "   ";
    cout << "[" << root->data << "]" << endl;

    printTree(root->left, level + 1);
}

// 🔹 підрахунок елементів
int countNodes(Node* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// 🔹 пошук вузла (для будь-якого дерева)
Node* findNode(Node* root, int key) {
    if (!root) return nullptr;
    if (root->data == key) return root;

    Node* left = findNode(root->left, key);
    if (left) return left;

    return findNode(root->right, key);
}

// 🔹 пошук батька (для будь-якого дерева)
Node* findParent(Node* root, int key) {
    if (!root) return nullptr;

    if ((root->left && root->left->data == key) ||
        (root->right && root->right->data == key))
        return root;

    Node* left = findParent(root->left, key);
    if (left) return left;

    return findParent(root->right, key);
}

// 🔹 видалення ВСЬОГО дерева/гілки (звільнення пам'яті)
void deleteWholeTree(Node* root) {
    if (!root) return;

    deleteWholeTree(root->left);
    deleteWholeTree(root->right);
    delete root;
}

// 🔹 видалення листа
Node* deleteLeaf(Node* root, int key) {
    Node* node = findNode(root, key);
    Node* parent = findParent(root, key);

    if (!node) return root;
    if (node->left || node->right) {
        cout << "Це не лист!\n";
        return root;
    }

    if (!parent) {
        delete node;
        return nullptr;
    }

    if (parent->left == node)
        parent->left = nullptr;
    else
        parent->right = nullptr;

    delete node;
    return root;
}

// 🔹 видалення вузла з 1 дитиною
Node* deleteOneChild(Node* root, int key) {
    Node* node = findNode(root, key);
    Node* parent = findParent(root, key);

    if (!node) return root;

    if ((node->left && node->right) || (!node->left && !node->right)) {
        cout << "Не підходить під умову!\n";
        return root;
    }

    Node* child = node->left ? node->left : node->right;

    if (!parent) {
        delete node;
        return child;
    }

    if (parent->left == node)
        parent->left = child;
    else
        parent->right = child;

    delete node;
    return root;
}

// 🔹 пошук мінімуму (для BST)
Node* findMin(Node* root) {
    while (root && root->left)
        root = root->left;
    return root;
}

// 🔹 універсальне видалення (для 2 дітей)
Node* deleteUniversal(Node* root, int key) {
    if (!root) return nullptr;

    if (key < root->data)
        root->left = deleteUniversal(root->left, key);
    else if (key > root->data)
        root->right = deleteUniversal(root->right, key);
    else {
        if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* minNode = findMin(root->right);
        root->data = minNode->data;
        root->right = deleteUniversal(root->right, minNode->data);
    }

    return root;
}

// 🔹 видалення вузла з 2 дітьми
Node* deleteTwoChildren(Node* root, int key) {
    Node* node = findNode(root, key);
    if (!node || !node->left || !node->right) {
        cout << "Не має двох дітей!\n";
        return root;
    }

    return deleteUniversal(root, key);
}

// 🔹 видалення гілки
Node* deleteSubtree(Node* root, int key) {
    if (!root) return nullptr;

    if (root->data == key) {
        deleteWholeTree(root);
        return nullptr;
    }

    root->left = deleteSubtree(root->left, key);
    root->right = deleteSubtree(root->right, key);

    return root;
}

// 🔹 inorder у масив
void storeInorder(Node* root, int arr[], int& index) {
    if (!root) return;

    storeInorder(root->left, arr, index);
    arr[index++] = root->data;
    storeInorder(root->right, arr, index);
}

// 🔹 побудова збалансованого
Node* buildBalanced(int arr[], int start, int end) {
    if (start > end) return nullptr;

    int mid = (start + end) / 2;
    Node* root = createNode(arr[mid]);

    root->left = buildBalanced(arr, start, mid - 1);
    root->right = buildBalanced(arr, mid + 1, end);

    return root;
}

// 🔹 балансування
Node* balanceTree(Node* root) {
    int n = countNodes(root);
    if (n == 0) return nullptr;

    int* arr = new int[n];
    int index = 0;

    storeInorder(root, arr, index);

    deleteWholeTree(root);

    Node* newRoot = buildBalanced(arr, 0, n - 1);

    delete[] arr;
    return newRoot;
}

// 🔹 меню
void menu() {
    cout << "\n--- МЕНЮ ---\n";
    cout << "1. Створити бінарне дерево\n";
    cout << "2. Створити BST\n";
    cout << "3. Вивести дерево\n";
    cout << "4. Додати елемент (BST)\n";
    cout << "5. Видалити лист\n";
    cout << "6. Видалити вузол з 1 дитиною\n";
    cout << "7. Видалити вузол з 2 дітьми\n";
    cout << "8. Видалити гілку\n";
    cout << "9. Збалансувати BST\n";
    cout << "10. Кількість елементів\n";
    cout << "0. Вихід\n";
}

// 🔹 main
int main() {
    Node* root = nullptr;
    int choice;

    do {
        menu();
        cin >> choice;

        switch (choice) {
        case 1: {
            int n;
            cout << "Кількість: ";
            cin >> n;
            root = createBinaryTree(n);
            break;
        }
        case 2: {
            int n;
            cout << "Кількість: ";
            cin >> n;
            root = createBST(n);
            break;
        }
        case 3:
            printTree(root);
            break;

        case 4: {
            int x;
            cout << "Введіть: ";
            cin >> x;
            root = insertBST(root, x);
            break;
        }

        case 5: {
            int x;
            cin >> x;
            root = deleteLeaf(root, x);
            break;
        }

        case 6: {
            int x;
            cin >> x;
            root = deleteOneChild(root, x);
            break;
        }

        case 7: {
            int x;
            cin >> x;
            root = deleteTwoChildren(root, x);
            break;
        }

        case 8: {
            int x;
            cin >> x;
            root = deleteSubtree(root, x);
            break;
        }

        case 9:
            root = balanceTree(root);
            break;

        case 10:
            cout << "Кількість: " << countNodes(root) << endl;
            break;

        }

    } while (choice != 0);

    deleteWholeTree(root);
    return 0;
}