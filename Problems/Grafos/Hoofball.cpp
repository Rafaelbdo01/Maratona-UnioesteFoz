//Link da questão: https://usaco.org/index.php?page=viewproblem2&cpid=808

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    vector<int> cow(n), conec(n, 1e8), grau(n, 0);

    for(int i=0;i<n;i++) cin >> cow[i];

    sort(all(cow));

    conec[0] = 1; conec[n-1] = n-2;
    grau[1]++; grau[n-2]++;

    for(int i=1;i<n-1;i++){

        if(abs(cow[i] - cow[i-1]) <= abs(cow[i] - cow[i+1])){

            conec[i] = i-1;
            grau[i-1]++;
        }

        else {
            
            grau[i+1]++;
            conec[i] = i + 1;
        }
    }

    int ans = 0;

    for(int i=0;i<n;i++){

        if(!grau[i]) ans++;

        if(grau[i] == 1)
            if(conec[conec[i]] == i and grau[conec[i]] == 1 and i < conec[i]) ans++;
    }

    cout << ans << endl;
}

signed main(){

    freopen("hoofball.in", "r", stdin);
    freopen("hoofball.out", "w", stdout);

    joaobobao;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}   
