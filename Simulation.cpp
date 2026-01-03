#include "Tree.h"
#include <stack>

bool Tree::findMinProcessAndDelete(Process& k) {
    if (root == nullptr) return false;

    // najlevlji proces
    Node* p = root;
    while (p != nullptr && !p->isLeaf()) {
        p = p->child[0];
    }
    if (!p) return false;
    int MinSlot = keySlotByRank(p, 0);
    k = p->keys[MinSlot];
    int deleted = k.id;

    // svi procesi se stavljaju u niz
    std::stack<Node*> st;
    std::vector<Process> v;
    st.push(root);

    while (!st.empty()) {
        Node* n = st.top(); st.pop();
        if (!n) continue;

        for (int r = 0; r < n->keyCount; r++) {
            int s = keySlotByRank(n, r);
            if (n->keys[s].id != 0) v.push_back(n->keys[s]);
        }
        for (int c = 0; c <= n->keyCount; c++) {
            if (n->child[c]) st.push(n->child[c]);
        }
    }


    clear();
    for (Process& p : v) {
        if (p.id == deleted) continue;
        insertProcess1(p);
    }
    return true;
}

int Tree::incrementProcessTimes(Process& k, int timeslice, bool& finished) {
    if (!findMinProcessAndDelete(k)) {
        finished = false;
        return 0;
    }
    int remainingTime = k.remainingTime();
    if (remainingTime <= 0) {
        finished = true;
        return 0;
    }
    int increment = (remainingTime < timeslice) ? remainingTime : timeslice;
    k.executionTime += increment;
    finished = k.finished();
    return increment;
}

void Tree::incrementTimeAll(int increment) {
    if (!root || increment <= 0) return;
    std::stack<Node*> st;
    std::vector<Process> reinsert;
    st.push(root);

    while (!st.empty()) {
        Node* p = st.top();
        st.pop();
        if (!p) continue;

        for (int r = 0; r < p->keyCount; r++) {
            int slot = keySlotByRank(p, r);
            if (p->keys[slot].id != 0) {
                reinsert.push_back(p->keys[slot]);
            }
        }
        for (int c = 0; c<= p->keyCount; c++) {
            if (p->child[c] != nullptr) st.push(p->child[c]);
        }
    }
    clear();

    for (Process& k : reinsert) {
        if (k.finished()) continue;
        if (k.waitingTime + increment < k.maximumWaitingTime) {
            k.waitingTime += increment;
        } else {
            k.waitingTime = k.waitingTime + increment - k.maximumWaitingTime;
        }
        insertProcess1(k);
    }
}

bool Tree::simulateOne(int timeslice) {
    if (!root) {
        cout << "Stablo je praznp!" << endl;
        return false;
    }

    Process curr;
    bool finished = false;

    int increment= incrementProcessTimes(curr, timeslice, finished);

    if (increment < 0) {
        return false; // ne bi smelo al za svk sluc
    }

    incrementTimeAll(increment);

    if (!finished) {
        insertProcess1(curr);
    }
    return true;
}

void Tree::simulateAll(ofstream& out, int timeslice) {
    if (!root) {
        cout << "Stablo je prazno!" << endl;
        return;
    }
    while (root != nullptr && root->keyCount > 0) {
        if (!simulateOne(timeslice)) {
            break;
        }
        printTree234(root, 0, out);
        out << "- - - - - - - - - - -" << endl;
    }
}

