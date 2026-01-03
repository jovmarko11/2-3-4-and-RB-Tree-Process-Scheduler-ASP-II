#include "Tree.h"

// ova funkcija pronalazi proces koji ima paramentre waitingTime, executionTime, prvi koji se pojavljuje u stablu od korena
bool Tree::searchProcess(Process& out, int waitingTime, int executionTime) const {
    if (root == nullptr) return false;

    Process key = Process(waitingTime, executionTime);
    Node* n = root;

    while (n != nullptr) {
        int r = 0;
        while (r < n->keyCount) {
            int slot = keySlotByRank(n, r);
            if (Process::compareValues(key, n->keys[slot]) <= 0) break;
            r++;
        }

        if (r < n->keyCount) {
            int slot = keySlotByRank(n, r);
            if (Process::compareValues(key, n->keys[slot]) == 0) {
                out = n->keys[slot];
                return true;
            }
        }
        n = n->child[r];
    }
    return false;
}

// trazi konkretan proces k u listi
bool Tree::find(Process& k, Node*& n, int& index) const {
    n = nullptr;
    index = -1;

    if (root == nullptr) return false;

    Node* m = root;
    while (m != nullptr) {
        int r = 0;

        while (r < m->keyCount) {
            int slot = keySlotByRank(m, r);
            if (Process::compareKeys(m->keys[slot], k) >= 0) break;
            r++;
        }
        if (r < m->keyCount) {
            int slot = keySlotByRank(m, r);
            if (Process::compareKeys(m->keys[slot], k) == 0) {
                n = m;
                index = slot;
                k = m->keys[slot];
                return true;
            }
        }
        m = m->child[r];
    }
    return false;
}


