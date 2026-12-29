//Link da questão: https://codeforces.com/problemset/problem/2030/A
//Nome da questão: A Gift From Orangutan
//Tags: constructive, greedy, math, sorting
//Rating: 800

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    vector<int> a(n);

    for(int i=0;i<n;i++) cin >> a[i];

    int maior = 0, menor = 1e8;

    for(int i=0;i<n;i++){
        
        maior = max(a[i], maior);
        menor = min(a[i], menor);
    }

    cout << (maior - menor) * (n - 1) << endl;
}   

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}