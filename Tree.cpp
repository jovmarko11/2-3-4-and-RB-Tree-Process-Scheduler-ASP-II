#include "Tree.h"

#include <queue>
#include <stack>

// timeToComplete - vreme potrebno za zavrsetak
// maximumWaitingTime - maksimalno vreme cekanja
// waitingTime - trenutno vreme cekanja
// executionTime - trenutno vreme izvrsavanja

Tree::Tree(): root(nullptr) {} // konstruktor
void Tree::clear() {
    if (!root) return;

    std::queue<Node*> q;
    std::stack<Node*> st;

    q.push(root);

    while (!q.empty()) {
        Node* n = q.front();
        q.pop();

        st.push(n);

        for (int i = 0; i <= n->keyCount; i++) {
            if (n->child[i]) {
                q.push(n->child[i]);
            }
        }
    }
    while (!st.empty()) {
        delete st.top();
        st.pop();
    }
    root = nullptr;
}
Tree::~Tree() {
    clear();
}

bool Tree::successor(Process &k, Process &succ) const {
    Node* p = nullptr;
    int idx = -1;
    if (!find(k, p, idx)) return false;

    // 1. slucaj - ako kljuc ima desno podstablo, succ je min u tom podstablu
    if (!p->isLeaf() && p->child[idx + 1] != nullptr) {
        p = p->child[idx + 1];
        while (!p->isLeaf())
            p = p->child[0];
        succ = p->keys[0];
        return true;
    }

    // 2. slucaj - ako je kljuc u listu i nije posl u cvoru succ je sledeci kljuc u tom cvoru
    if (p->isLeaf() && idx + 1 < p->keyCount) {
        succ = p->keys[idx + 1];
        return true;
    }

    // 3. slucaj - ako nema ni desnog podst ni sledeceg kljuca u cv penjanje dok se ne dodje do pretka iz levog podst
    Node* curr = p;
    Node* parent = p->parent;
    while (parent != nullptr) {
        int j = 0;
        while (j <= parent->keyCount && parent->child[j] != curr)
            j++;
        if (j < parent->keyCount) {
            succ = parent->keys[j];
            return true;
        }
        curr = parent;
        parent = parent->parent;
    }
    return false;
}

bool Tree::pomocniDelete(Node* n){
    int childPos = 0;
    while (childPos <= n->parent->keyCount && n->parent->child[childPos] != n) childPos++;

    // pozajmljivanje od levog brata - postoji i ima keyCount >= 2. Uzimanje najveceg elementa;
    if (childPos > 0) {
        Node* left = n->parent->child[childPos - 1];

        if (left != nullptr && left->keyCount >= 2) {
            Process borrowed = left->keys[left->keyCount - 1];
            left->keyCount--;

            Process sep = n->parent->keys[childPos - 1];
            n->parent->keys[childPos - 1] = borrowed;

            // n ima jedan kluc i nalazi se na poziciji 0
            n->keys[0] = sep;
            n->child[1] =n->child[0];
            n->child[0] = left->child[left->keyCount + 1];
            return true;
        }
    }

    // pozajmljivanje od desnog brata - postoji i keyCount >= 2;
    if (childPos < n->parent->keyCount){
        Node* right = n->parent->child[childPos + 1];

        if (right != nullptr && right->keyCount >= 2){
            Process borrowed = right->keys[0];

            Process sep = n->parent->keys[childPos];
            n->parent->keys[childPos] = borrowed;

            n->keys[0] = sep;
            n->child[1] = right->child[0];

            for (int i = 1; i < right->keyCount; i++){
                right->keys[i-1] = right->keys[i]; // pomeri za jedno mesto ulevo
                right->child[i - 1] = right->child[i];
            }
            right->child[right->keyCount - 1] = right->child[right->keyCount];
            right->keyCount--;

            return true;
        }
    }

    // pozajmljivanje nije moguce - radi se spajanje dva cvora; broj elemenata mora biti <= m - 1;
    // prvo pokusaj sa levim bratom, znamo da nema dovoljan br el za beznedno pozajmljivanje
    if (childPos > 0 && n->parent->child[childPos - 1] != nullptr) {
        n->keyCount--; // n vise ne postoji
        n->parent->child[childPos] = nullptr;

        n->parent->child[childPos - 1]->keys[1] = n->parent->keys[childPos - 1];// prebaci element iz oca u left
        n->parent->child[childPos - 1]->child[2] = n->child[0];
        n->parent->child[childPos - 1]->keyCount = 2; // ovo je levi cvor od n, u koji je dodat element iz oca 0 - n sada ne postoji
        for (int i = childPos; i < n->parent->keyCount; i++){
            n->parent->keys[i - 1] = n->parent->keys[i]; // pomeri kljuceve ulevo u parent
            n->parent->child[i] = n->parent->child[i + 1]; // pomeri pokazivace na node ulevo u parent
        }
        n->parent->keyCount--; // parent gubi jedan element (separator left i node)
    }

    if (childPos < n->parent->keyCount && n->parent->child[childPos + 1] != nullptr){
        n->keyCount--;
        n->parent->child[childPos] = nullptr;

        n->parent->child[childPos + 1]->keys[1] = n->parent->child[childPos + 1]->keys[0];
        n->parent->child[childPos + 1]->child[2] = n->parent->child[childPos + 1]->child[1];
        n->parent->child[childPos + 1]->child[1] = n->parent->child[childPos + 1]->child[0];

        n->parent->child[childPos + 1]->keys[0] = n->parent->keys[childPos];
        n->parent->child[childPos + 1]->child[0] = n->child[0];
        n->parent->child[childPos + 1]->keyCount = 2;
        n->parent->child[childPos] = n->parent->child[childPos + 1];

        n->parent->keyCount--;
    }
	return false;
}

bool Tree::deleteProcess(Process &k) {
    // prosledjuje se konktretan proces za koji se zna da postoji u stablu;
    Process p = k;
    Node* n = nullptr;
    int index = -1;

    if (!find(p, n, index)) return false; // locirao cvor i index na kome se nalazi proces

    // 1. cvor je list i ima >= od 2 kljuca (bezbedno brisanje)
    if (n->isLeaf() && n->keyCount >= 2) {
        for (int i = index; i <= n->keyCount - 1; i++) {
            n->keys[i] = n->keys[i + 1];
        }
        n->keyCount--;
    	nameToId.erase(k.name);
        return true;
    }
    // 2. brise se iz roota, samo root postoji
    if (n->isLeaf() && n->parent == nullptr){
        for (int i = index; i < n->keyCount - 1; i++){
            n->keys[i] = n->keys[i + 1];
        }
        n->keyCount--;
        if (n->keyCount == 0){
            root = nullptr;
        }
    	nameToId.erase(k.name);
        return true;
    }

    // 3. brise se iz lista, moguca propagacija do korena
    if (!n->isLeaf()) {
        Node* p = n;
        n = p->child[index + 1];
        while (!n->isLeaf()){
            n = n->child[0];
        }
        p->keys[index] = n->keys[0];

        for (int i = 1; i < n->keyCount; i++){
            n->keys[i - 1] = n->keys[i];
        }
        n->keyCount--;
    }

    while (n->keyCount == 0 && n->parent != nullptr){
        pomocniDelete(n);
        n = n->parent;
    }

    if (root->keyCount == 0){
        root = root->child[0];
    }

    return false;
}

