// Lab 2: Skip List vs. AVL Tree (Insert, Search, Delete) (C++17)
// Author: Ankit Kumar | Roll No. 631 | USN: 01FE25BCS386 | 3rd Semester

#include <algorithm>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

class SkipList {
    static constexpr int MAX_LVL = 16;
    struct Node {
        int key;
        std::vector<Node*> forward;
        Node(int k, int lvl) : key(k), forward(lvl + 1, nullptr) {}
    };
    Node* head;
    int level = 0;
    std::mt19937 rng{42};

    int randomLevel() {
        int lvl = 0;
        while (lvl < MAX_LVL && (rng() & 1)) ++lvl;
        return lvl;
    }

public:
    SkipList() { head = new Node(-1, MAX_LVL); }
    ~SkipList() {
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->forward[0];
            delete cur;
            cur = nxt;
        }
    }

    bool search(int key) const {
        Node* cur = head;
        for (int i = level; i >= 0; --i) {
            while (cur->forward[i] && cur->forward[i]->key < key) cur = cur->forward[i];
        }
        cur = cur->forward[0];
        return cur && cur->key == key;
    }

    void insert(int key) {
        std::vector<Node*> update(MAX_LVL + 1, head);
        Node* cur = head;
        for (int i = level; i >= 0; --i) {
            while (cur->forward[i] && cur->forward[i]->key < key) cur = cur->forward[i];
            update[i] = cur;
        }
        cur = cur->forward[0];
        if (!cur || cur->key != key) {
            int r = randomLevel();
            if (r > level) {
                for (int i = level + 1; i <= r; ++i) update[i] = head;
                level = r;
            }
            Node* node = new Node(key, r);
            for (int i = 0; i <= r; ++i) {
                node->forward[i] = update[i]->forward[i];
                update[i]->forward[i] = node;
            }
        }
    }

    bool erase(int key) {
        std::vector<Node*> update(MAX_LVL + 1, nullptr);
        Node* cur = head;
        for (int i = level; i >= 0; --i) {
            while (cur->forward[i] && cur->forward[i]->key < key) cur = cur->forward[i];
            update[i] = cur;
        }
        cur = cur->forward[0];
        if (!cur || cur->key != key) return false;
        for (int i = 0; i <= level; ++i) {
            if (update[i]->forward[i] != cur) break;
            update[i]->forward[i] = cur->forward[i];
        }
        delete cur;
        while (level > 0 && !head->forward[level]) --level;
        return true;
    }
};

class AVLTree {
    struct Node {
        int key, h = 1;
        Node *left = nullptr, *right = nullptr;
        explicit Node(int k) : key(k) {}
    };
    Node* root = nullptr;

    static int ht(Node* n) { return n ? n->h : 0; }
    static int bf(Node* n) { return n ? ht(n->left) - ht(n->right) : 0; }
    static void upd(Node* n) { n->h = 1 + std::max(ht(n->left), ht(n->right)); }

    static Node* rotRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        upd(y); upd(x);
        return x;
    }
    static Node* rotLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        upd(x); upd(y);
        return y;
    }
    static Node* balance(Node* n) {
        upd(n);
        int b = bf(n);
        if (b > 1) {
            if (bf(n->left) < 0) n->left = rotLeft(n->left);
            return rotRight(n);
        }
        if (b < -1) {
            if (bf(n->right) > 0) n->right = rotRight(n->right);
            return rotLeft(n);
        }
        return n;
    }
    static Node* ins(Node* n, int k) {
        if (!n) return new Node(k);
        if (k < n->key) n->left = ins(n->left, k);
        else if (k > n->key) n->right = ins(n->right, k);
        else return n;
        return balance(n);
    }
    static Node* minNode(Node* n) {
        while (n->left) n = n->left;
        return n;
    }
    static Node* del(Node* n, int k) {
        if (!n) return nullptr;
        if (k < n->key) n->left = del(n->left, k);
        else if (k > n->key) n->right = del(n->right, k);
        else {
            if (!n->left || !n->right) {
                Node* tmp = n->left ? n->left : n->right;
                delete n;
                return tmp;
            }
            Node* succ = minNode(n->right);
            n->key = succ->key;
            n->right = del(n->right, succ->key);
        }
        return balance(n);
    }
    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }

public:
    ~AVLTree() { destroy(root); }
    void insert(int k) { root = ins(root, k); }
    void erase(int k) { root = del(root, k); }
    bool search(int k) const {
        Node* c = root;
        while (c) {
            if (k == c->key) return true;
            c = (k < c->key) ? c->left : c->right;
        }
        return false;
    }
};

int main() {
    // Test 1 (Normal) & Test 2 (Boundary: empty/single) & Test 3 (Special: duplicate + missing delete)
    SkipList sl;
    AVLTree avl;
    assert(!sl.search(10) && !sl.erase(10));
    for (int x : {15, 5, 25, 10, 20, 10}) {
        sl.insert(x);
        avl.insert(x);
    }
    assert(sl.search(20) && avl.search(20));
    assert(sl.erase(10));
    avl.erase(10);
    assert(!sl.search(10) && !avl.search(10));

    std::cout << "All 3 test cases PASSED.\n";
    std::cout << "Key 20 present: true, Key 10 after delete: false\n\n";

    std::mt19937 rng(99);
    std::cout << "N,SkipList_ms,AVL_ms\n";
    for (int n : {1000, 5000, 10000, 20000, 40000}) {
        std::vector<int> keys(n);
        for (int i = 0; i < n; ++i) keys[i] = static_cast<int>(rng() % (n * 10));

        SkipList s;
        AVLTree a;

        auto t1 = std::chrono::steady_clock::now();
        for (int k : keys) s.insert(k);
        for (int k : keys) assert(s.search(k));
        auto t2 = std::chrono::steady_clock::now();
        for (int k : keys) a.insert(k);
        for (int k : keys) assert(a.search(k));
        auto t3 = std::chrono::steady_clock::now();

        double msSL  = std::chrono::duration<double, std::milli>(t2 - t1).count();
        double msAVL = std::chrono::duration<double, std::milli>(t3 - t2).count();
        std::cout << n << "," << std::fixed << std::setprecision(4) << msSL << "," << msAVL << "\n";
    }
    return 0;
}
