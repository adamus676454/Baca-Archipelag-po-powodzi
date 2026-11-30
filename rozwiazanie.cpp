#include "extra.h"
using namespace std;

struct DSU {
    vector<int> parent, rozmiar;
    int wyspy = 0, najwieksza = 0;
    long long pary = 0;

    DSU(int n) : parent(n, -1), rozmiar(n, 1) {}

    int znajdz(int x) {
        if (parent[x] == x) return x;
        return parent[x] = znajdz(parent[x]);
    }

    void dodaj(int x) {
        parent[x] = x;
        ++wyspy;
        najwieksza = max(najwieksza, 1);
    }

    void polacz(int a, int b) {
        if (parent[b] == -1) return;
        a = znajdz(a);
        b = znajdz(b);
        if (a == b) return;
        if (rozmiar[a] < rozmiar[b]) swap(a, b);
        pary += 1LL * rozmiar[a] * rozmiar[b];
        parent[b] = a;
        rozmiar[a] += rozmiar[b];
        --wyspy;
        najwieksza = max(najwieksza, rozmiar[a]);
    }
};

struct Wynik {
    int wyspy, najwieksza;
    long long pary;
};

int main() {

    int n, m, q;
    cin >> n >> m >> q;
    int N = n * m;

    vector<pair<int, int>> pola(N), zapytania(q);
    for (int i = 0; i < N; ++i) {
        cin >> pola[i].first;
        pola[i].second = i;
    }
    for (int i = 0; i < q; ++i) {
        cin >> zapytania[i].first;
        zapytania[i].second = i;
    }

    sort(pola.rbegin(), pola.rend());
    sort(zapytania.rbegin(), zapytania.rend());

    DSU dsu(N);
    vector<Wynik> wynik(q);
    int k = 0;

    for (auto [poziom, numer] : zapytania) {
        while (k < N && pola[k].first > poziom) {
            int x = pola[k].second;
            dsu.dodaj(x);
            if (x >= m) dsu.polacz(x, x - m);
            if (x + m < N) dsu.polacz(x, x + m);
            if (x % m > 0) dsu.polacz(x, x - 1);
            if (x % m + 1 < m) dsu.polacz(x, x + 1);
            ++k;
        }
        wynik[numer] = {dsu.wyspy, dsu.najwieksza, dsu.pary};
    }

    for (auto [wyspy, najwieksza, pary] : wynik)
        cout << wyspy << ' ' << najwieksza << ' ' << pary << '\n';
}