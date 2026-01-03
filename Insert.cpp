#include "Tree.h"
#include <stack>

bool isEmptyKey(const Process& k) {
    return k.id == 0;
}

int childRankForKey (const Node* n, const Process& k) {
    int r = 0;
    while (r < n->keyCount) {
        int slot = keySlotByRank(n, r);
        if (Process::compareKeys(k, n->keys[slot]) <= 0) break;
        r++;
    }
    return r;
}

int Node::insertProcessIntoNode1(const Process& k) {
    if (isFull()) return -1;

    if (keyCount == 0) {
        keys[1] = k;
        keyCount = 1;
        return 1;
    }

    if (keyCount == 1) {
        if (Process::compareKeys(k, keys[1]) < 0) {
            keys[0] = k; // k je manji ide levo
            keyCount = 2;
            return 0;
        } else {
            keys[2] = k; // k je veci ide desno
            keyCount = 2;
            return 2;
        }
    }

    if (keyCount == 2) {
        // 0, 1 slucaj
        if (!isEmptyKey(keys[0])) {
            if (Process::compareKeys(k, keys[0]) < 0) {
                keys[2] = keys[1];
                keys[1] = keys[0];
                keys[0] = k;
                keyCount = 3;
                return 0;
            }
            if (Process::compareKeys(k, keys[1]) < 0) {
                keys[2] = keys[1];
                keys[1] = k;
                keyCount = 3;
                return 1;
            }
            keys[2] = k;
            keyCount = 3;
            return 2;
        }
        // 1, 2 slucaj
        if (Process::compareKeys(k, keys[1]) < 0) {
            keys[0] = k;
            keyCount = 3;
            return 0;
        }
        if (Process::compareKeys(k, keys[2]) < 0) {
            keys[0] = keys[1];
            keys[1] = k;
            keyCount = 3;
            return 1;
        }
        keys[0] = keys[1];
        keys[1] = keys[2];
        keys[2] = k;
        keyCount = 3;
        return 2;
    }
    return -1;
}

void Tree::addChild(Node* parent, const Process& k, Node* child) {
    int r = childRankForKey(parent, k);

    for (int j = parent->keyCount; j > r + 1; --j) {
        parent->child[j] = parent->child[j - 1];
    }
    parent->child[r + 1] = child;
    if (child) child->parent = parent;
}

void Tree::createNewRoot(const Process& k, Node* left, Node* right) {
    root = new Node();
    root->insertProcessIntoNode1(k);
    root->child[0] = left;
    root->child[1] = right;
    left->parent = root;
    right->parent = root;
}

std::pair<Process, Node*> Tree::splitAndInsert(Node* p, const Process& k, Node* newChild) {
    /*
     razbija pun cvor na dva cvora
     ubacuje prosledjenni kljuc k i njegovo podstablo newChild u novi cvor i vraca sredisnji proces
     */
    Process mean = p->keys[1];
    Node* rightNode = new Node();
    rightNode->parent = p->parent;

    Process leftKey = p->keys[0];
    Process rightKey = p->keys[2];
    Node* oldChild2 = p->child[2];
    Node* oldChild3 = p->child[3];

    // resetovanje p postaje levi node
    p->keys[1] = leftKey;
    p->keyCount = 1;
    p->keys[0] = p->keys[2] = Process();
    p->child[2] = p->child[3] = nullptr;

    // rightnode
    rightNode->keys[1] = rightKey;
    rightNode->keyCount = 1;
    rightNode->child[0] = oldChild2;
    rightNode->child[1] = oldChild3;
    if (rightNode->child[0]) rightNode->child[0]->parent = rightNode;
    if (rightNode->child[1]) rightNode->child[1]->parent = rightNode;

    // ubacivanje k
    Node* place = nullptr;
    int r;
    if (Process::compareKeys(k, mean) < 0) {
        place = p;
        r = childRankForKey(place, k);
    }
    else {
        place = rightNode;
        r = childRankForKey(rightNode, k);
    }
    place->insertProcessIntoNode1(k);

    // pomeranje dece
    if (newChild) {
        for (int j = place->keyCount; j > r + 1; --j) {
            place->child[j] = place->child[j - 1];
        }
        place->child[r + 1] = newChild;
        newChild->parent = place;
    }
    return {mean, rightNode};
}

void Tree::insertProcess1(const Process& k) {
    // 1. prazno stablo
    if (root == nullptr){
        root = new Node();
        root->insertProcessIntoNode1(k); // !!!
        return;
    }

    // dodji do lista u kome treba insert;
    std::stack<Node*> st;
    Node* p = root;

    while (!p->isLeaf()) {
        st.push(p);
        int r = childRankForKey(p, k);
        p = p->child[r];
    }
    // umetanje ako list nije pun
    if (!p->isFull()) {
        p->insertProcessIntoNode1(k);
        return;
    }

    // 3. List je pun - mora split bottom up
   auto splitResult = splitAndInsert(p, k, nullptr);
    Process upKey = splitResult.first;
    Node* upRightChild = splitResult.second;

    while (!st.empty()) {
        Node* curr = st.top();
        st.pop();

        if (!curr->isFull()) {
            curr->insertProcessIntoNode1(upKey);
            addChild(curr, upKey, upRightChild);
            return;
        }
        splitResult = splitAndInsert(curr, upKey, upRightChild);
        upKey = splitResult.first;
        upRightChild = splitResult.second;
    }
    createNewRoot(upKey, root, upRightChild);
}

void Tree::loadFromFile(ifstream &in) {
    if (!in) {
        cout << "Greska! Datoteka ne postoji." << endl;
        return;
    }
    clear();
    nameToId.clear();
    nextId = 1;

    int timeToComplete, maximumWaitingTime;
    std::string name;

    while (in >> name >> timeToComplete >> maximumWaitingTime) {
        Process p;
        p.id = nextId++; // za ID
        p.name = name;
        p.timeToComplete = timeToComplete;
        p.maximumWaitingTime = maximumWaitingTime;
        p.waitingTime = 0;
        p.executionTime = 0;

        nameToId[name] = p.id; // mapa iz koje se dobija id preko name;

        insertProcess1(p);
    }
}