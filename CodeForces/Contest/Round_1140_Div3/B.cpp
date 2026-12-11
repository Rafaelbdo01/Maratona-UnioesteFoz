//Link da questão: 

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    priority_queue<pair<int,int>> pq;

    for(int i=1;i<=n;i++){
        
        int x; cin >> x;
        pq.push({x, i});
    }

    int ans = 0;
    int idx = 1;

    while(!pq.empty()){

        auto [x, y] = pq.top(); pq.pop();

        ans += abs(idx - y);
        idx = y;
    }

    cout << ans << endl;
}

signed main(){

    //freopen("balancing.in", "r", stdin);
    //freopen("balancing.out", "w", stdout);

    joaobobao;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}
