
#ifndef DOM_II_TREE_H
#define DOM_II_TREE_H
#include <string>
#include <iostream>
#include <fstream>
#include <unordered_map>

using namespace std;


struct Process {
    int id = 0;
    string name;

    int timeToComplete = 0; // vreme potrebno za zavrsetak
    int maximumWaitingTime = 0; // maksimalno vreme cekanja
    int waitingTime = 0; // trenutno vreme cekanja
    int executionTime = 0; // trenutno vreme izvrsavanja

    // konstruktori:
    Process() = default;
    Process(const std::string& name, int ttc, int mwt, int id) : name(name), timeToComplete(ttc), maximumWaitingTime(mwt), id(id) {} // ovaj se koristi za citanje;
    Process(int wt, int et) : waitingTime(wt), executionTime(et) {} // ovaj se koristi za search;

    // metode:
    int remainingTime() const {
        return timeToComplete - executionTime;
    }
    bool finished() {
        return remainingTime() <= 0;
    }

    static int compareKeys(const Process& a, const Process& b) { // koristi ga find da nadje konkretan proces
        if (a.waitingTime != b.waitingTime) {
            return (a.waitingTime < b.waitingTime) ? -1 : 1;
        }
        if (a.executionTime != b.executionTime) {
            return (a.executionTime < b.executionTime) ? -1 : 1;
        }
        if (a.id != b.id) {
            return (a.id < b.id) ? -1 : 1;
        }
        return 0;
    }

    static int compareValues(const Process& a, const Process& b) { // koristi ga search da nadje prvi sa ovakvim osobinama
        if (a.waitingTime != b.waitingTime) {
            return (a.waitingTime < b.waitingTime) ? -1 : 1;
        }
        if (a.executionTime != b.executionTime) {
            return (a.executionTime < b.executionTime) ? -1 : 1;
        }
        return 0;
    }

    friend ostream& operator<<(ostream& str, Process p) {
        str << p.name;
        return str;
    }
};

struct Node {
    int keyCount = 0;
    Process keys[3];
    Node* child[4] = {nullptr, nullptr, nullptr, nullptr};
    Node* parent = nullptr;

    Node() = default;

    bool isFull() const {
        return keyCount == 3;}

    bool isEmpty() const {
        return keyCount == 0;
    }

    bool isLeaf() const {
        for (int i = 0; i < 4; i++) {
            if (child[i] != nullptr)
                return false;
        }
        return true;
    }

    int insertProcessIntoNode1(const Process &k);
};

class Tree {
public:

    int nextId = 1;
    Node* root = nullptr;
    unordered_map<string, int> nameToId;

    Tree();
    ~Tree();

    void loadFromFile(ifstream &in);

    void clear(); // brise stablo po reverse level orderu

    void insertProcess1(const Process &k); // ubacuje proces u stablo

    void addChild(Node *parent, const Process &k, Node *child);

    void createNewRoot(const Process &k, Node *left, Node *right);

    std::pair<Process, Node *> splitAndInsert(Node *p, const Process &k, Node *newChild);

    bool successor(Process &k, Process &succ) const;

    bool find(Process& k, Node*& n, int &index) const;

    bool searchProcess(Process &out, int executionTime, int waitingTime) const;

    bool deleteProcess(Process &k);


    bool simulateOne(int timeslice); // promena maximum waiting time

    void simulateAll(ofstream& out, int timeslice); // kompletna simulacija uz ispis stabla po koracima u datoteku

    bool findMinProcessAndDelete(Process &k);

    int incrementProcessTimes(Process &k, int timeslice, bool &finished);

    void incrementTimeAll(int increment);

private:

    // pomocne funkcije:
    bool pomocniDelete(Node *n);
};

inline char color(int slot) {
    return (slot == 1) ? 'B' : 'R';
}

inline void printProcess(std:: ostream& out, const Process& p, int slot) {
    out << p.name << "(" << p.waitingTime << "," << p.executionTime << "," << color(slot) << ")";
}

inline int keySlotByRank(const Node* n, int r) {
    if (n->keyCount == 1) return 1;
    if (n->keyCount == 2) {
        return (n->keys[0].id != 0) ? r : (r + 1);
    }
    return r; // keyCount = 3
/*
 * 1 kljuc - rank 0
 * 2 kljuca - rank 0 (manji) i rank 1 (veci)
 * 3 kljuca - rank 0, 1, 2
 */
}

inline void printTree234(const Node* root, const int depth, std::ostream& out) {
    if (!root) return;

    if (root->isLeaf()){
        for (int i = 0; i < depth; i++) out << "        ";

        for (int r = 0; r < root->keyCount; r++) {
            int slot = keySlotByRank(root, r);
            out << " ";
            printProcess(out, root->keys[slot], slot);
        }
        out << endl;
        return;
    }
    for (int r = root->keyCount; r > 0; --r) {
        printTree234(root->child[r], depth + 1, out);

        for (int i = 0; i < depth; i++) out << "       ";
        int slot = keySlotByRank(root, r - 1);
        printProcess(out, root->keys[slot], slot);
        out << endl;
    }
    printTree234(root->child[0], depth + 1, out);
}

#endif //DOM_II_TREE_H


