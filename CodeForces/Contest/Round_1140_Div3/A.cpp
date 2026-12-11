//Link da questão: 

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    vector<int> key(n);

    for(int i=0;i<n;i++) cin >> key[i];

    int ans = 1e8;

    for(int i=0;i<n;i++){

        if(key[i] == 2 or key[i] == 5 or key[i] == 8 or key[i] == 11 or key[i] == 14){

            continue;
        }

        ans = min(ans, key[i]);
    }

    if(ans != 1e8) cout << ans << endl;
    else cout << "-1\n";
}

signed main(){

    //freopen("balancing.in", "r", stdin);
    //freopen("balancing.out", "w", stdout);

    joaobobao;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}
