#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

// 1. Generowanie liczb
void generuj(int tab[], int n) {
    for (int i = 0; i < n; i++) {
        tab[i] = rand() % 10;
    }
}

// 2. Sortowanie kubełkowe
void bucketSort(int tab[], int n) {
    int kubelki[10] = {0};

    for (int i = 0; i < n; i++) {
        kubelki[tab[i]]++;
    }

    int index = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < kubelki[i]; j++) {
            tab[index++] = i;
        }
    }
}

// 3. Zapis do pliku
void zapisz(int tab[], int n, long long czas) {
    ofstream plik("wynik.txt");

    for (int i = 0; i < n; i++) {
        plik << tab[i] << " ";
    }

    plik << endl << endl;
    plik << "Czas (sortowanie + zapis): " << czas << " ns";

    plik.close();
}

int main() {
    const int n = 50000;
    int tab[n];+

    srand(time(NULL));

    generuj(tab, n);

    // 🔴 START pomiaru
    auto start = chrono::high_resolution_clock::now();

    bucketSort(tab, n);
    // zapis też wchodzi w czas
    ofstream plik("wynik.txt");

    for (int i = 0; i < n; i++) {
        plik << tab[i] << " ";
    }

    auto end = chrono::high_resolution_clock::now();
    // 🔴 KONIEC pomiaru

    long long czas = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    // dopisanie czasu na końcu
    plik << endl << endl;
    plik << "Czas (sortowanie + zapis): " << czas << " ns";

    plik.close();

    cout << "Gotowe. Sprawdz plik wynik.txt\n";

    return 0;
}
