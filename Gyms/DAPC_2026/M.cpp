#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fastio cin.tie(0) -> sync_with_stdio(0)

signed main(){

    fastio;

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

    return 0;
}
