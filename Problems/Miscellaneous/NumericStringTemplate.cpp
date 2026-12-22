// Link da questão: https://codeforces.com/problemset/problem/2000/C

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

struct Frequencia {
    int quant = 0;
    vector<int> idx;

    bool operator<(const Frequencia& other) const {
        if (quant != other.quant) return quant < other.quant;
        return idx < other.idx;
    }

    bool operator==(const Frequencia& other) const {
        return quant == other.quant && idx == other.idx;
    }
};

void solve() {

    int n; cin >> n;
    vector<Frequencia> tem;
    map<int, Frequencia> countf;
    vector<int> num(n);

    for (int i = 0; i < n; i++) cin >> num[i];
    for (int i = 0; i < n; i++) {
        countf[num[i]].idx.pb(i);
        countf[num[i]].quant++;
    }
    for (auto a : countf) {
        if (a.second.quant > 1) tem.pb(a.second);
    }

    sort(all(tem));

    int m; cin >> m;

    for (int i = 0; i < m; i++) {

        string s; cin >> s;
        vector<Frequencia> freqs;
        vector<pair<int, vector<int>>> f(26);

        if ((int)s.size() == n) {

            for (int j = 0; j < n; j++) {
                f[s[j] - 'a'].first++;
                f[s[j] - 'a'].second.pb(j);
            }
            for (auto a : f) {
                if (a.first > 1) freqs.pb({a.first, a.second});
            }

            sort(all(freqs));

            if (freqs == tem) {
                cout << "YES\n";
            } else {
                cout << "NO\n";
            }

        } else {
            cout << "NO\n";
        }
    }
}

signed main() {

    fastio;

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
