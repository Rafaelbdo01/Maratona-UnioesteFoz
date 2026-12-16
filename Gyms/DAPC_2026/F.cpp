//Link da questao: https://codeforces.com/gym/106730/problem/F
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    vector<pair<int, string>> p;

    for(int i=0;i<n;i++){

        string s; int x;
        cin >> s >> x;
        p.push_back({x, s});
    }

    sort(p.rbegin(), p.rend());

    cout << p[0].second << endl;
}

signed main(){

    fastio;

    int t=1; //cin >> t;

    while(t--) solve();
} 
