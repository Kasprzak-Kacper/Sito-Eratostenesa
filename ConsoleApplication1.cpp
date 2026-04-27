#include <iostream>
#include <vector>
#include <map>

using namespace std;

class SitoEratostenesa {
private:
    int N;
    vector<bool> czyPierwsza;
    vector<int> liczbyPierwsze;
    vector<int> pochodne;

public:
    SitoEratostenesa(int n) : N(n) {
        czyPierwsza.resize(N + 1, true);
    }

    void obliczSito() {
        czyPierwsza[0] = czyPierwsza[1] = false;

        for (int i = 2; i * i <= N; i++) {
            if (czyPierwsza[i]) {
                for (int j = i * i; j <= N; j += i) {
                    czyPierwsza[j] = false;
                }
            }
        }

        for (int i = 2; i <= N; i++) {
            if (czyPierwsza[i]) {
                liczbyPierwsze.push_back(i);
            }
        }
    }

    void obliczPochodne() {
        for (size_t i = 1; i < liczbyPierwsze.size(); i++) {
            int roznica = liczbyPierwsze[i] - liczbyPierwsze[i - 1];
            pochodne.push_back(roznica);
        }
    }

    void wypiszLiczbyPierwsze() {
        cout << "Liczby pierwsze: " << endl;
        for (int p : liczbyPierwsze) {
            cout << p << " ";
        }
        cout << "\n\n";
    }

    void wypiszPochodne() {
        cout << "Pochodne (roznice miedzy kolejnymi liczbami pierwszymi): " << endl;
        for (size_t i = 0; i < pochodne.size(); i++) {
            cout << liczbyPierwsze[i] << " -> " << liczbyPierwsze[i + 1]
                << " : " << pochodne[i] << "\n";
        }
        cout << "\n";
    }

    void statystykaPochodnych() {
        map<int, int> licznik;

        for (int r : pochodne) {
            licznik[r]++;
        }

        int maxWystapien = 0;
        int najczestsza = -1;

        cout << "Statystyka roznic:\n";
        for (auto& para : licznik) {
            cout << "Roznica " << para.first << ": "
                << para.second << " razy\n";

            if (para.second > maxWystapien) {
                maxWystapien = para.second;
                najczestsza = para.first;
            }
        }

        cout << "\nNajczestsza roznica: "
            << najczestsza << " (" << maxWystapien << " razy)\n";
    }
};

int main() {
    int N;
    cout << "Podaj N: ";
    cin >> N;

    SitoEratostenesa sito(N);

    sito.obliczSito();
    sito.obliczPochodne();

    sito.wypiszLiczbyPierwsze();
    sito.wypiszPochodne();
    sito.statystykaPochodnych();

    return 0;
}