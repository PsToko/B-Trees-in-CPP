#include <sortseq.h>
#include <dict.h>
#include <LEDA/core/list.h>
#include <LEDA/core/array.h>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <ctime>

using namespace leda;

class BTreeNode {
public:
    array<int> keys;  // Use LEDA array for keys
    int t;
    array<BTreeNode*> C;  // Use LEDA array for child pointers
    int n;
    bool leaf;

    BTreeNode(int _t, bool _leaf);
    void insertNonFull(int k);
    void splitChild(int i, BTreeNode *y);
    BTreeNode *search(int k);
    void deleteKey(int k);
    void removeFromLeaf(int idx);
    void removeFromNonLeaf(int idx);
    int getPred(int idx);
    int getSucc(int idx);
    void fill(int idx);
    void borrowFromPrev(int idx);
    void borrowFromNext(int idx);
    void merge(int idx);
    void printNode();
    void printTree(const std::string& prefix, bool _leaf);
};

class BTree {
public:
    BTreeNode *root;
    int t;

    BTree(int _t) {
        root = NULL;
        t = _t;
    }

    BTreeNode *search(int k) {
        return (root == NULL) ? NULL : root->search(k);
    }

    void insert(int k);
    void deleteKey(int k);
    void printTree();
};

BTreeNode::BTreeNode(int _t, bool _leaf) {
    t = _t;
    leaf = _leaf;
    keys = array<int>(2 * t - 1);  // Initialize LEDA array for keys
    C = array<BTreeNode*>(2 * t);  // Initialize LEDA array for child pointers
    n = 0;
}

void BTreeNode::insertNonFull(int k) {
    int i = n - 1;
    if (leaf) {
        while (i >= 0 && keys[i] > k) {
            keys[i + 1] = keys[i];
            i--;
        }
        keys[i + 1] = k;
        n = n + 1;
        // std::cout << "Inserted " << k << " into leaf node." << std::endl;
        printNode();
    } else {
        while (i >= 0 && keys[i] > k) {
            i--;
        }
        if (C[i + 1]->n == 2 * t - 1) {
            splitChild(i + 1, C[i + 1]);
            if (keys[i + 1] < k) {
                i++;
            }
        }
        C[i + 1]->insertNonFull(k);
    }
}

void BTreeNode::splitChild(int i, BTreeNode *y) {
    BTreeNode *z = new BTreeNode(y->t, y->leaf);
    z->n = t - 1;
    for (int j = 0; j < t - 1; j++) {
        z->keys[j] = y->keys[j + t];
    }
    if (!y->leaf) {
        for (int j = 0; j < t; j++) {
            z->C[j] = y->C[j + t];
        }
    }
    y->n = t - 1;
    for (int j = n; j >= i + 1; j--) {
        C[j + 1] = C[j];
    }
    C[i + 1] = z;
    for (int j = n - 1; j >= i; j--) {
        keys[j + 1] = keys[j];
    }
    keys[i] = y->keys[t - 1];
    n = n + 1;
    // std::cout << "Split child at index " << i << std::endl;
    printNode();
    z->printNode();
}

BTreeNode* BTreeNode::search(int k) {
    int i = 0;
    while (i < n && k > keys[i]) {
        i++;
    }
    if (i < n && keys[i] == k) {
        // std::cout << "Found " << k << " in node." << std::endl;
        return this;
    }
    if (leaf) {
        // std::cout << "The key " << k << " is not present in the tree." << std::endl;
        return NULL;
    }
    return C[i]->search(k);
}

void BTreeNode::deleteKey(int k) {
    int idx = 0;
    while (idx < n && keys[idx] < k) {
        idx++;
    }

    if (idx < n && keys[idx] == k) {
        if (leaf) {
            removeFromLeaf(idx);
        } else {
            removeFromNonLeaf(idx);
        }
    } else {
        if (leaf) {
            // std::cout << "The key " << k << " is not present in the tree.\n";
            return;
        }
        bool flag = ((idx == n) ? true : false);
        if (C[idx]->n < t) {
            fill(idx);
        }
        if (flag && idx > n) {
            C[idx - 1]->deleteKey(k);
        } else {
            C[idx]->deleteKey(k);
        }
    }
}

void BTreeNode::removeFromLeaf(int idx) {
    for (int i = idx + 1; i < n; ++i) {
        keys[i - 1] = keys[i];
    }
    n--;
    // std::cout << "Removed key from leaf node. Remaining keys: ";
    // printNode();
}

void BTreeNode::removeFromNonLeaf(int idx) {
    int k = keys[idx];

    if (C[idx]->n >= t) {
        int pred = getPred(idx);
        keys[idx] = pred;
        C[idx]->deleteKey(pred);
    } else if (C[idx + 1]->n >= t) {
        int succ = getSucc(idx);
        keys[idx] = succ;
        C[idx + 1]->deleteKey(succ);
    } else {
        merge(idx);
        C[idx]->deleteKey(k);
    }
    // std::cout << "Removed key " << k << " from non-leaf node." << std::endl;
}

int BTreeNode::getPred(int idx) {
    BTreeNode *cur = C[idx];
    while (!cur->leaf) {
        cur = cur->C[cur->n];
    }
    return cur->keys[cur->n - 1];
}

int BTreeNode::getSucc(int idx) {
    BTreeNode *cur = C[idx + 1];
    while (!cur->leaf) {
        cur = cur->C[0];
    }
    return cur->keys[0];
}

void BTreeNode::fill(int idx) {
    if (idx != 0 && C[idx - 1]->n >= t) {
        borrowFromPrev(idx);
    } else if (idx != n && C[idx + 1]->n >= t) {
        borrowFromNext(idx);
    } else {
        if (idx != n) {
            merge(idx);
        } else {
            merge(idx - 1);
        }
    }
}

void BTreeNode::borrowFromPrev(int idx) {
    BTreeNode *child = C[idx];
    BTreeNode *sibling = C[idx - 1];
    for (int i = child->n - 1; i >= 0; --i) {
        child->keys[i + 1] = child->keys[i];
    }
    if (!child->leaf) {
        for (int i = child->n; i >= 0; --i) {
            child->C[i + 1] = child->C[i];
        }
    }
    child->keys[0] = keys[idx - 1];
    if (!child->leaf) {
        child->C[0] = sibling->C[sibling->n];
    }
    keys[idx - 1] = sibling->keys[sibling->n - 1];
    child->n += 1;
    sibling->n -= 1;
    // std::cout << "Borrowed from previous sibling at index " << idx << std::endl;
    printNode();
    sibling->printNode();
}

void BTreeNode::borrowFromNext(int idx) {
    BTreeNode *child = C[idx];
    BTreeNode *sibling = C[idx + 1];
    child->keys[child->n] = keys[idx];
    if (!(child->leaf)) {
        child->C[child->n + 1] = sibling->C[0];
    }
    keys[idx] = sibling->keys[0];
    for (int i = 1; i < sibling->n; ++i) {
        sibling->keys[i - 1] = sibling->keys[i];
    }
    if (!sibling->leaf) {
        for (int i = 1; i <= sibling->n; ++i) {
            sibling->C[i - 1] = sibling->C[i];
        }
    }
    child->n += 1;
    sibling->n -= 1;
    // std::cout << "Borrowed from next sibling at index " << idx << std::endl;
    printNode();
    sibling->printNode();
}

void BTreeNode::merge(int idx) {
    BTreeNode *child = C[idx];
    BTreeNode *sibling = C[idx + 1];
    child->keys[t - 1] = keys[idx];
    for (int i = 0; i < sibling->n; ++i) {
        child->keys[i + t] = sibling->keys[i];
    }
    if (!child->leaf) {
        for (int i = 0; i <= sibling->n; ++i) {
            child->C[i + t] = sibling->C[i];
        }
    }
    for (int i = idx + 1; i < n; ++i) {
        keys[i - 1] = keys[i];
    }
    for (int i = idx + 2; i <= n; ++i) {
        C[i - 1] = C[i];
    }
    child->n += sibling->n + 1;
    n--;
    delete sibling;
    // std::cout << "Merged child nodes at index " << idx << std::endl;
}

void BTreeNode::printNode() {
  //  std::cout << "Node keys: ";
    for (int i = 0; i < n; ++i) {
  //      std::cout << keys[i] << " ";
    }
  //  std::cout << "\n";
}

void BTreeNode::printTree(const std::string& prefix, bool isLeft) {
    std::cout << prefix;
    std::cout << (isLeft ? "├── " : "└── ");
    std::cout << "Node keys: ";
    for (int i = 0; i < n; ++i) {
        std::cout << keys[i] << " ";
    }
    std::cout << "\n";
    if (!leaf) {
        for (int i = 0; i <= n; i++) {
            C[i]->printTree(prefix + (isLeft ? "│   " : "    "), i < n);
        }
    }
}

void BTree::printTree() {
    if (root) {
        root->printTree("", false);
    } else {
        std::cout << "The tree is empty\n";
    }
}


void BTree::insert(int k) {
    if (root == NULL) {
        root = new BTreeNode(t, true);
        root->keys[0] = k;
        root->n = 1;
    } else {
        if (root->n == 2 * t - 1) {
            BTreeNode *s = new BTreeNode(t, false);
            s->C[0] = root;
            s->splitChild(0, root);
            int i = 0;
            if (s->keys[0] < k) {
                i++;
            }
            s->C[i]->insertNonFull(k);
            root = s;
        } else {
            root->insertNonFull(k);
        }
    }
    // std::cout << "Inserted key " << k << " into BTree." << std::endl;
}

void BTree::deleteKey(int k) {
    if (!root) {
        std::cout << "The tree is empty\n";
        return;
    }
    root->deleteKey(k);
    if (root->n == 0) {
        BTreeNode *tmp = root;
        if (root->leaf) {
            root = NULL;
        } else {
            root = root->C[0];
        }
        delete tmp;
    }
    // std::cout << "Deleted key " << k << " from BTree." << std::endl;
}


int main() {
    srand(static_cast<unsigned>(time(0)));
    BTree t(3);  // A B-Tree with min degree 3

    int n = 1000000;

    srand(time(0));

    clock_t start = clock();

    // Insert random keys into the B-Tree
    for (int i = 0; i < n; i++) {
        int key = rand() % 100000;
        t.insert(key);
       // std::cout << "Inserted key: " << key << std::endl;
    }

    std::cout << "\nB-Tree structure after insertions:\n";
  //  t.printTree();

    clock_t end = clock();
    double insertionTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "B-Tree Insertion Time: " << insertionTime << " seconds.\n";


    start = clock();

    for (int i = 0; i < n; i++) {
        int key = rand() % 100000;
        BTreeNode *result = t.search(key);
        if (result != NULL) {
        //    std::cout << "Found key " << key << std::endl;
        } else {
        //    std::cout << "Key " << key << " not found.\n";
        }
    }
    std::cout << "\nB-Tree structure after search:\n";
 //   t.printTree();

    end = clock();
    double searchTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "B-Tree Search Time: " << searchTime << " seconds.\n";

    start = clock();

    // Delete random keys from the B-Tree
    for (int i = 0; i < n; i++) {
        int key = rand() % 100000;
        t.deleteKey(key);
   //     std::cout << "Deleted key: " << key << std::endl;
    }

    std::cout << "\nB-Tree structure after deletions:\n";
  //  t.printTree();

    end = clock();
    double deletionTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "B-Tree Deletion Time: " << deletionTime << " seconds.\n"<<std::endl;

    performanceTestDictionary();

    std::cout << " " << std::endl;

    performanceTestSortSeq();

    return 0;
}

