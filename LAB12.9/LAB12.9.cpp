#include <iostream>
#include <Windows.h>

using namespace std;

struct Node
{
	Node* left,
		* right;
	int  info;
};

Node* insertBST(Node* root, int value)
{
    if (root == NULL)
    {
        Node* newNode = new Node;
        newNode->info = value;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }
    if (value < root->info)
        root->left = insertBST(root->left, value);
    else if (value > root->info)
        root->right = insertBST(root->right, value);

    return root;
}
Node* createBST(int n)
{
    Node* root = NULL;
    int value;
    for (int i = 0; i < n; i++)
    {
        cout << "Введіть елемент: ";
        cin >> value;
        root = insertBST(root, value);
    }
    return root;
}
void PrintTree(Node* root, int level, int current)
{
    if (root != NULL)
    {
        PrintTree(root->right, level + 1, current);
        for (int i = 1; i <= level; i++)
            cout << "    ";
        if (root->info == current)
            cout << "[" << root->info << "]" << endl;
        else
            cout << root->info << endl;
        PrintTree(root->left, level + 1, current);
    }
}
void inorder(Node* root, int arr[], int& index)
{
    if (root != NULL) {

        inorder(root->left, arr, index);

        arr[index] = root->info; index++;

        inorder(root->right, arr, index);
    }
}
Node* buildBalanced(int arr[], int left, int right)
{
    if (left > right) return NULL;

    int mid = (left + right) / 2;

    Node* newNode = new Node;
    newNode->info = arr[mid];
    newNode->left = buildBalanced(arr, left, mid - 1);
    newNode->right = buildBalanced(arr, mid + 1 , right);
    return newNode;
}
void deleteSubtree(Node* root)
{
    if (root == NULL) return;
    deleteSubtree(root->left);
    deleteSubtree(root->right);
    delete root;
}
Node* balanceBST(Node* root)
{
    int arr[100];
    int index = 0;
    inorder(root, arr, index);
    deleteSubtree(root);
    Node* newRoot = buildBalanced(arr, 0, index - 1);
    return newRoot;
}
Node* deleteLeaf(Node* root, int value)
{
    if (root == NULL) return NULL;

    if (value < root->info)
        root->left = deleteLeaf(root->left, value);
    else if (value > root->info)
        root->right = deleteLeaf(root->right, value);
    else 
    {
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }
        else
            cout << "Вузол не є листком!" << endl;
    }
    return root;
}
Node* deleteOneChild(Node* root, int value)
{
    if (root == NULL) return NULL;
    if (value < root->info)
        root->left = deleteOneChild(root->left, value);
    else if (value > root->info)
        root->right = deleteOneChild(root->right, value);
    else
    {
        if (root->left != NULL && root->right == NULL) 
        {
            Node* temp = root->left; 
            delete root;
            return temp;
        }
        if (root->left == NULL && root->right != NULL) 
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->left != NULL && root->right != NULL || root->left == NULL && root->right == NULL) 
        {
            cout << "Вузол має два нащадки або є листком!" << endl;
        }
    }
    return root;
}
Node* findMin(Node* root)
{
    while (root->left != NULL)
        root = root->left;
    return root;
}
Node* deleteTwoChildren(Node* root, int value)
{
    if (root == NULL) return NULL;
    if (value < root->info)
        root->left = deleteTwoChildren(root->left, value);
    else if (value > root->info)
        root->right = deleteTwoChildren(root->right, value);
    else
    {
        if (root->left != NULL && root->right != NULL)
        {
            Node* min = findMin(root->right);
            root->info = min->info;
            root->right = deleteLeaf(root->right, min->info);
        }
        else
            cout << "Вузол не має двох нащадків!" << endl;
    }
    return root;
}
Node* deleteBranch(Node* root, int value)
{
    if (root == NULL) return NULL;
    if (value < root->info)
        root->left = deleteBranch(root->left, value);
    else if (value > root->info)
        root->right = deleteBranch(root->right, value);
    else
    {
        deleteSubtree(root); 
        return NULL;
    }
    return root;
}
int countNodes(Node* root)
{
    if (root == NULL)
        return 0;
    else
        return 1 + countNodes(root->left) + countNodes(root->right);
}
int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Node* root = NULL;
    int choice, value, n;

    do {
        cout << endl;
        cout << "------МЕНЮ------" << endl;
        cout << "1. Створити BST" << endl;
        cout << "2. Вивести дерево" << endl;
        cout << "3. Збалансувати" << endl;
        cout << "4. Видалити листок" << endl;
        cout << "5. Видалити вузол з одним нащадком" << endl;
        cout << "6. Видалити вузол з двома нащадками" << endl;
        cout << "7. Видалити гілку" << endl;
        cout << "8. Підрахувати кількість елементів" << endl;
        cout << "9. Додавання елемента" << endl;
        cout << "0. Вийти" << endl;
        cout << endl;
        cout << "Виберіть дію:";
        cin >> choice;

        switch (choice)
        {
        case 1: 
            cout << "Введіть кількість елементів: ";
            cin >> n;
            root = createBST(n);
            break;
        case 2:
            cout << "Введіть елемент для виділення (або -1 якщо не потрібно): ";
            cin >> value;
            PrintTree(root, 0, value);
            break;
        case 3:
            root = balanceBST(root);
            break;
        case 4:
            cout << "Введіть значення: ";
            cin >> value;
            root = deleteLeaf(root, value);
            break;
        case 5:
            cout << "Введіть значення: ";
            cin >> value;
            root = deleteOneChild(root, value);
            break;
        case 6:
            cout << "Введіть значення: ";
            cin >> value;
            root = deleteTwoChildren(root, value);
            break;
        case 7:
            cout << "Введіть значення: ";
            cin >> value;
            root = deleteBranch(root, value);
            break;
        case 8:
            cout << countNodes(root) << endl;
            break;
        case 9:
            cout << "Введіть значення: ";
            cin >> value;
            root = insertBST(root, value);
            break;
        case 0:
            break;
        default:
            cout << "Ви ввели помилкове значення! "
                "Слід ввести число - номер вибраного пункту меню" << endl;
        }
    } while (choice != 0);

    return 0;
}