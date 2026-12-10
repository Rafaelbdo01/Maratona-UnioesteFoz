//Link da questão: https://usaco.org/index.php?page=viewproblem2&cpid=940

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void dfs(int v, int alvo, int n, vector<vector<int>> &g, vector <int> &visited){

    visited[v] = 1;

    for(auto u : g[v]){

        if(!visited[u]){

            dfs(u, alvo, n, g, visited);
        }
    }
}

void solve(){

    int n; cin >> n;
    
    vector<vector<int>> g (n+1);
    
    for(int i=1;i<n;i++){

        int x, y; cin >> x >> y;
        g[x].pb(y);
    }

    for(int i=1;i<=n;i++){

        bool achei = true;

        for(int j=1;j<=n;j++){

            vector<int> visited(n+1, 0);
            dfs(j, i, n, g, visited);

            if(!visited[i]) {achei = false; break;}
        }

        if(achei){

            cout << i << endl;
            return;
        }
    }

    cout << "-1\n";
    return;
}

signed main(){

    freopen("factory.in", "r", stdin);
    freopen("factory.out", "w", stdout);

    joaobobao;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}
