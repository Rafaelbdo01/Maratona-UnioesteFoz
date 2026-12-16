//Link da questao: https://codeforces.com/gym/106730/problem/E
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){
    int n, maior = 0; cin >> n;
    vector<int> num(n, 0);
    for(int i=0; i<n; i++) cin >> num[i];
    
    sort(num.begin(), num.end());

    for(int i=0; i<n; i++) maior = max(maior, (num[i]*(n-i)));
    cout << maior << endl;
 
}

signed main(){

    fastio;

    int t=1; //cin >> t;

    while(t--) solve();
}
