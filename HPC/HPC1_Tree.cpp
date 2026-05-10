#include <iostream>
#include <queue>
#include <omp.h>
using namespace std;


struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = NULL;
    }
};


Node* insert(Node* root, int val) {
    if (root == NULL)
        return new Node(val);

    if (val < root->data)
        root->left = insert(root->left, val);
    else
        root->right = insert(root->right, val);

    return root;
}

void printTree(Node* root) {
    if (!root) return;

    queue<Node*> q;
    q.push(root);

    cout << "\nTree (Level-wise):\n";

    while (!q.empty()) {
        int size = q.size();

        while (size--) {
            Node* temp = q.front();
            q.pop();

            cout << temp->data << " ";

            if (temp->left) q.push(temp->left);
            if (temp->right) q.push(temp->right);
        }
        cout << endl; 
    }
}

void parallelBFS(Node* root) {
    if (!root) return;

    cout << "BFS: ";
    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int size = q.size();

        #pragma omp parallel for
        for (int i = 0; i < size; i++) {
            Node* current;

            #pragma omp critical
            {
                current = q.front();
                q.pop();
                cout << current->data << " ";
            }

            #pragma omp critical
            {
                if (current->left) q.push(current->left);
                if (current->right) q.push(current->right);
            }
        }
    }
}


void dfsUtil(Node* node) {
    if (!node) return;

    #pragma omp critical
    cout << node->data << " ";

    #pragma omp parallel sections
    {
        #pragma omp section
        dfsUtil(node->left);

        #pragma omp section
        dfsUtil(node->right);
    }
}


void parallelDFS(Node* root) {
    cout << "\nDFS: ";

    #pragma omp parallel
    {
        #pragma omp single
        dfsUtil(root);
    }
}


int main() {
    int n, val;
    cout << "Enter number of nodes: ";
    cin >> n;

    Node* root = NULL;

    cout << "Enter node values: ";
    for (int i = 0; i < n; i++) {
        cin >> val;
        root = insert(root, val);
    }

    printTree(root);

    // BFS Timing
    double start_bfs = omp_get_wtime();

    parallelBFS(root);

    double end_bfs = omp_get_wtime();

    // DFS Timing
    double start_dfs = omp_get_wtime();

    parallelDFS(root);

    double end_dfs = omp_get_wtime();

    // Display times
    cout << "\n\nBFS Time: "
         << (end_bfs - start_bfs) << " seconds";

    cout << "\nDFS Time: "
         << (end_dfs - start_dfs) << " seconds";

    return 0;
}