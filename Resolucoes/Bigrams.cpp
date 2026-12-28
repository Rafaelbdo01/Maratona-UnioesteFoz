//Link da questão: https://codeforces.com/problemset/problem/2242/A
//Nome da questão: Bigrams
//Tags: sorting, string
//Rating: 800

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int k; cin >> k;
    vector<int> a(k);

    for(int i=0;i<k;i++) cin >> a[i];

    int quant = 0, maior = 0;

    for(auto c : a){

        if(c == 2) quant++;
        maior = max(c, maior);
    }

    if(quant >= 2 or maior >= 3) cout << "Yes\n";
    else cout << "No\n";
}

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}