#include<iostream>
#include<string>
#include<algorithm>
using namespace std;

class Student{
    public:
    int rollNo;
    string name;
    float marks;

    Student(int r = 0, string n = "", float m = 0)
        : rollNo(r), name(n), marks(m) {}
};

class AVLTree{
    private:

    struct Node{
        Student data;
        Node* left;
        Node* right;
        int height;

        Node(Student s) : data(s), left(nullptr), right(nullptr), height(1) {}
    };
    Node* root;

    int getHeight(Node* node){
        return node ? node->height : 0;
    }
    int getBalance(Node* node){
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }
    Node* rightRotate(Node* y){
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        return x;
    }
    Node* leftRotate(Node* x){
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        return y;
    }
    Node* insert(Node* node, Student s){
        if(!node)
            return new Node(s);
        if(s.rollNo < node->data.rollNo)
            node->left = insert(node->left, s);
        else if(s.rollNo > node->data.rollNo)
            node->right = insert(node->right, s);
        else {
            cout << "Duplicate roll number not allowed.\n";
            return node;
        }
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if(balance > 1 && s.rollNo < node->left->data.rollNo)
            return rightRotate(node);
        if(balance < -1 && s.rollNo > node->right->data.rollNo)
            return leftRotate(node);
        if(balance > 1 && s.rollNo > node->left->data.rollNo){
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if(balance < -1 && s.rollNo < node->right->data.rollNo){
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
    Node* minValueNode(Node* node){
        Node* current = node;
        while(current->left)
            current = current->left;
        return current;
    }
    Node* deleteNode(Node* root, int rollNo){
        if(!root)
            return root;
        if(rollNo < root->data.rollNo)
            root->left = deleteNode(root->left, rollNo);
        else if(rollNo > root->data.rollNo)
            root->right = deleteNode(root->right, rollNo);
        else{
            if(!root->left || !root->right){
                Node* temp = root->left ? root->left : root->right;
                if(!temp){
                    temp = root;
                    root = nullptr;
                } else
                    *root = *temp;
                delete temp;
            } else{
                Node* temp = minValueNode(root->right);
                root->data = temp->data;
                root->right = deleteNode(root->right, temp->data.rollNo);
            }
        }
        if(!root)
            return root;

        root->height = 1 + max(getHeight(root->left), getHeight(root->right));
        int balance = getBalance(root);

        if(balance > 1 && getBalance(root->left) >= 0)
            return rightRotate(root);
        if(balance > 1 && getBalance(root->left) < 0){
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
        if(balance < -1 && getBalance(root->right) <= 0)
            return leftRotate(root);
        if(balance < -1 && getBalance(root->right) > 0){
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }
        return root;
    }
    void searchStudent(Node* root, int rollNo){
        if(!root){
            cout << "Student with roll number " << rollNo << " not found.\n";
            return;
        }
        if(rollNo == root->data.rollNo){
            cout << "Student Found: Roll No: " << root->data.rollNo << ", Name: " << root->data.name << ", Marks: " << root->data.marks << "\n";
            return;
        }
        if(rollNo < root->data.rollNo)
            searchStudent(root->left, rollNo);
        else
            searchStudent(root->right, rollNo);
    }
    void inOrder(Node* root){
        if(root){
            inOrder(root->left);
            cout << "Roll No: " << root->data.rollNo << ", Name: " << root->data.name << ", Marks: " << root->data.marks << "\n";
            inOrder(root->right);
        }
    }
    void freeTree(Node* root){
        if(!root) return;
        freeTree(root->left);
        freeTree(root->right);
        delete root;
    }
    
    public:

    AVLTree() : root(nullptr) {}

    void insert(Student s) {
        root = insert(root, s);
    }
    void remove(int rollNo) {
        root = deleteNode(root, rollNo);
    }
    void display() {
        inOrder(root);
    }
    void search(int rollNo) {
        searchStudent(root, rollNo);
    }
    ~AVLTree() {
        freeTree(root);
    }
};




int main(){
    AVLTree tree;
    int choice;
    cout << "Student Record Management System (using AVL Tree)";
    do{
        cout << "\n1. Add Student\n2. Delete Student\n3. Search Student\n4. Display All Students\n5. Exit\nEnter your choice: ";
        cin >> choice;
        switch(choice){
            case 1:{
                int roll;
                float marks;
                string name;

                cout << "Enter Roll No: ";
                cin >> roll;
                cin.ignore();

                cout << "Enter Name: ";
                getline(cin, name);

                cout << "Enter Marks: ";
                cin >> marks;

                tree.insert(Student(roll, name, marks));
                break;
            }
            case 2:{
                int roll;
                cout << "Enter Roll No to delete: ";
                cin >> roll;
                tree.remove(roll);
                cout << "Student deleted if existed.\n";
                break;
            }
            case 3:{
                int roll;
                cout << "Enter Roll No to search: ";
                cin >> roll;
                tree.search(roll);
                break;
            }
            case 4:
                cout << "Student Records:\n";
                tree.display();
                break;
            case 5:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while(choice != 5);
    return 0;
}
