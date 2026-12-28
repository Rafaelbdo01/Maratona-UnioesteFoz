//Link da questão: https://codeforces.com/problemset/problem/1900/A

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    string s; cin >> s;

    int atual = 0;
    vector<int> seq;

    for(int i=0;i<n;i++){

        if(s[i] == '.') atual++;
        if(s[i] == '#' or i == n-1){
            seq.pb(atual);
            atual = 0;
        }
    }

    int menor = 1e8;

    for(auto a : seq){

        if(a >= 3) menor = min(a, menor);
    }

    int ans = 0;

    if(menor != 1e8) ans += 2;
    
    else{

        for(auto a : seq){

            ans += a;
        }
    }

    cout << ans << endl;
}

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}
