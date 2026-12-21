//Link da questão: https://codeforces.com/gym/106730/problem/I

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

struct Arrow{
    int x, y;
    char d;
};

void solve(){
    int n, m, k; cin >> n >> m >> k;
    vector<Arrow> f(k);
    unordered_map<int, set<pair<int,int>>> mx, my;
    vector<vector<pair<int,int>>> cells(k);

    for(int i = 0; i < k; i++){
        int tx, ty; cin >> tx >> ty;
        string s; cin >> s;

        mx[tx].emplace(ty, i);
        my[ty].emplace(tx, i);
        cells[i].pb({tx, ty});

        for(auto c : s){
            if(c == 'L') tx -= 1;
            if(c == 'R') tx += 1;
            if(c == 'U') ty += 1;
            if(c == 'D') ty -= 1;

            mx[tx].emplace(ty, i);
            my[ty].emplace(tx, i);
            cells[i].pb({tx, ty});
        }

        f[i] = {tx, ty, s.back()};
    }

    auto find_blocker = [&](int i) -> int {
        int x = f[i].x, y = f[i].y;
        char d = f[i].d;

        if(d == 'R'){
            auto it = my.find(y);
            if(it == my.end()) return -1;
            auto &st = it->second;
            auto nxt = st.upper_bound({x, k});
            return (nxt == st.end()) ? -1 : nxt->second;
        }
        else if(d == 'L'){
            auto it = my.find(y);
            if(it == my.end()) return -1;
            auto &st = it->second;
            auto nxt = st.lower_bound({x, -1}); 
            if(nxt == st.begin()) return -1;
            --nxt;                              
            return nxt->second;
        }
        else if(d == 'U'){
            auto it = mx.find(x);
            if(it == mx.end()) return -1;
            auto &st = it->second;
            auto nxt = st.upper_bound({y, k});
            return (nxt == st.end()) ? -1 : nxt->second;
        }
        else {
            auto it = mx.find(x);
            if(it == mx.end()) return -1;
            auto &st = it->second;
            auto nxt = st.lower_bound({y, -1}); 
            if(nxt == st.begin()) return -1;
            --nxt;                             
            return nxt->second;
        }
    };

    vector<vector<int>> waiting(k);
    queue<int> q;

    for(int i = 0; i < k; i++){
        int b = find_blocker(i);
        if(b == -1) q.push(i);
        else waiting[b].pb(i);
    }

    int ans = 0;
    while(!q.empty()){
        int v = q.front(); q.pop();
        ans++;

        for(auto [cx, cy] : cells[v]){
            mx[cx].erase({cy, v});
            my[cy].erase({cx, v});
        }

        for(int u : waiting[v]){
            int b = find_blocker(u);
            if(b == -1) q.push(u);
            else waiting[b].pb(u);
        }
        waiting[v].clear();
    }

    cout << ans << '\n';
}

signed main(){
    fastio;
    int t = 1; // cin >> t;
    while(t--) solve();
    return 0;
}
