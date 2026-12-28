//Link da questão: https://codeforces.com/problemset/problem/2051/C

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n, m, k; cin >> n >> m >> k;
    map<int,int> sei;
    vector<int> lista(m);

    for(int i=0;i<m;i++) cin >> lista[i];
    
    for(int i=0;i<k;i++){

        int x; cin >> x;
        sei[x] = 1;
    }

    vector<int> ans;

    for(auto a : lista){

        if(k == n) ans.pb(1);

        else if(!sei[a]){
            if(k == n-1) ans.pb(1);
            else ans.pb(0);
        }

        else if(sei[a]){
            ans.pb(0);
        }
    }

    for(auto a : ans) cout << a; cout << endl;
}

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}
