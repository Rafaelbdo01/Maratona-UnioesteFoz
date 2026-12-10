//Link da questão: https://usaco.org/index.php?page=viewproblem2&cpid=916

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void percorre(int v, int n, vector<vector<int>> &g, vector<int> &ans){

    set<int> temp;

    for(auto u : g[v]){
        for(int i=1;i<=n;i++){

            if(i == v) continue;

            sort(all(g[i]));
            auto it = lower_bound(all(g[i]), u);

            if(it != g[i].end() and *it == u){

                temp.insert({ans[i]});
            }
        }
    }

    vector<int> disp(5, 0);

    for(auto i : temp){

        disp[i] = 1;
    }

    for(int i=1;i<=4;i++) 

        if(!disp[i]){

            ans[v] = i;
            return;
        }
}

void solve(){

    int n, m; cin >> n >> m;
    vector<vector<int>> g(n+1);
    vector<int> ans(n+1, 0);

    for(int i=1;i<=m;i++){

        int x, y; cin >> x >> y;
        g[x].pb(i);
        g[y].pb(i);
    }

    for(int i=1;i<=n;i++) percorre(i, n, g, ans);

    for(int i=1;i<=n;i++) cout << ans[i];
    cout << endl;
    
    return;
}

signed main(){

    freopen("revegetate.in", "r", stdin);
    freopen("revegetate.out", "w", stdout);

    joaobobao;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}
