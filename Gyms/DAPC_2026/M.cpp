//Link da questão: https://codeforces.com/gym/106730/problem/M

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int x, y; cin >> x >> y;

    int Nt = 0, Np = 0;

    Nt += 1;
    Np += x;

    while (Nt != Np){
        if (Nt > Np){
            Nt += 1;
            Np += x;
        }else if (Np > Nt){
            Nt += y;
            Np += 1;
        }
    }

    cout << (Nt + Np) / 2 << endl;
}

signed main(){

    joaobobao;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}
