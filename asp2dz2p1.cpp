#include <iostream>
#include "Tree.h"
#include <string>
#include <fstream>

using namespace std;

enum MenuChoice {
    NEW_TREE= 1,
    LOAD_FROM_FILE = 2,
    INSERT_PROCESS = 3,
    SEARCH_PROCESS = 4,
    DELETE_PROCESS = 5,
    PRINT_TREE = 6,
    SIMULATION_STEP = 7,
    WHOLE_SIMULATION = 8,
    MANIPULATION = 9,
    QUIT = 0
};

void menu() {
    cout << "       -Process Scheduler-" << endl;
    cout << "1. Kreiranje praznog stabla " << endl;
    cout << "2. Ucitavanje procesa iz datoteke " << endl;
    cout << "3. Ubacivanje novog procesa " << endl;
    cout << "4. Pretraga procesa" << endl;
    cout << "5. Brisanje procesa " << endl;
    cout << "6. Ispis stabla (2-3-4 ili Red-Black)" << endl;
    cout << "7. Izvrsavanje jednog koraka simulacije" << endl;
    cout << "8. Izvrsavanje kompletne simulacije - ispis u datoteku " << endl;
    cout << "9. Citanje i manipulacija procesa." << endl;
    cout << "0. Izlaz iz menija " << endl;
}

int readInt(const string &prompt) {
    // strogo pozitivan broj
    int a;
    while (true) {
        cout << prompt;
        if (cin >> a && a >= 0) return a;

        cout << "Neispravan unos. Pokusajte ponovo.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string readString(const string &prompt) {
    string a;
    cout << prompt;
    cin >> a;
    return a;
}

int askPrint() {
    cout << "Izaberite ispis stabla" << endl;
    cout << "1. 2-3-4 stablo" << endl;
    cout << "2. Red-Black stablo" << endl;
    cout << "0. Povratak na glavni meni" << endl;
    int c = readInt("Izbor: ");
    return c;
}

bool readFile(ifstream& in) {
    string filename;
    while (true) {
        cout << "Unesite ime datoteke: ";
        cin >> filename;

        in.close();
        in.clear();
        in.open(filename);
        if (in.is_open())
            return true;
        // cout << "Greska! Fajl nije pronadjen." << endl;
        return false;
    }
}

int main() {
    Tree t;

    while (true) {
        menu();
        int c = readInt("Unesite opciju: ");

        switch (c) {
            case QUIT:
                cout << "Kraj programa.";
                return 0;

            case NEW_TREE: {
                t.clear();
                cout << "Novo prazno stablo je kreirano." << endl;
                break;
            }

            case INSERT_PROCESS: {
                string a = readString("Unesite naziv procesa (name): ");
                int timeToComplete = readInt("Unesite vreme potrebno za zavrsetak procesa (time to complete): ");
                int maximumWaitingTime = readInt("Unesite maksimalno vreme cekanja procesa (maximum waiting time): ");
                int nextId = ++t.nextId;
                Process k = Process(a, timeToComplete, maximumWaitingTime, nextId);
                t.nameToId[a] = k.id;
                t.insertProcess1(k);
                break;
            }

            case LOAD_FROM_FILE: {
                ifstream in;
                if (!readFile(in)) {
                    cout << "Greska! Fajl nije pronadjen." << endl;
                    break;
                }
                t.loadFromFile(in);
                break;
            }

            case SEARCH_PROCESS: {
                int waitingTime = readInt("Unesite trenutno vreme cekanja (waiting time): ");
                int executionTime = readInt("Unesite trenutno vreme izvrsavanja (execution time): ");
                Process key;
                if (t.searchProcess(key, executionTime, waitingTime)) {
                    cout << "Proces: " << key.name << " - " << " Time to Complete = " << key.timeToComplete << " Maximum Waiting Time = " << key.maximumWaitingTime << endl;
                    break;
                }
                cout << "Proces nije pronadjen." << endl;
                break;
            }

            case DELETE_PROCESS: {
                int waitingTime = readInt("Unesite trenutno vreme cekanja (waiting time): ");
                int executionTime = readInt("Unesite trenutno vreme izvrsavanja (execution time): ");
                Process key;
                if (t.searchProcess(key, executionTime, waitingTime)) {
                    t.deleteProcess(key);
                    cout << "Izbrisan proces." << endl;

                } else {
                    cout << "Proces nije proandjen." << endl;
                }
                    break;
            }

            case PRINT_TREE: {
                if (t.root == nullptr) {
                    cout << "Stablo je prazno." << endl;
                    break;
                }
                {
                    cout << "Stablo je prazno." << endl;
                }
                int option = askPrint();
                if (option == 0) break;
                if (option == 1) { // 2-3-4
                    cout << "TODO - Print 2-3-4 operatorom <<" << endl;
                    printTree234(t.root, 0, std::cout);
                    break;
                }
                else if (option == 2) {
                    cout << "TODO - Print RB operatorom << " << endl;
                }
                else {
                    cout << "Nepostojeca opcija prikazivanja stabla." << endl;
                }
                break;
            }

            case SIMULATION_STEP: {
                int timeslice = readInt("Unesite timeslice: ");
                t.simulateOne(timeslice);
                printTree234(t.root, 0, std::cout);
                break;
            }

            case WHOLE_SIMULATION: {
                int timeslice = readInt("Unesite timeslice: ");
                std::ofstream sim("simulation.txt");
                t.simulateAll(sim, timeslice);
                sim.close();
                break;
            }

            case MANIPULATION: {
                string name = readString("Unesite naziv procesa (name): ");
                auto it = t.nameToId.find(name);
                if (it == t.nameToId.end()) {
                    cout << "Proces sa tim imenom ne postoji!" << endl;
                    break;
                }
                int waitingTime = readInt("Unesite trenutno vreme cekanja (waiting time): ");
                int executionTime = readInt("Unesite trenutno vreme izvrsavanja (execution time): ");


                int id = it->second;

                Process key;
                key.waitingTime = waitingTime;
                key.executionTime = executionTime;
                key.id = id;

                Node* n = nullptr;
                int idx = -1;

                if (!t.find(key, n, idx)) {
                    cout << "Proces nije pronadjen (ne poklapaju se vremena)!" << endl;
                    break;
                }
                int newMaxWT = readInt("Unesite novo maksimalno vreme cekanja: ");

                n->keys[idx].maximumWaitingTime = newMaxWT;
                cout << "Maximum waiting time je uspesno izmenjen." << endl;

                break;
            }

            default: {
                cout << "Nepostojeca opcija." << endl;
                break;
            }

        }
    }

}

