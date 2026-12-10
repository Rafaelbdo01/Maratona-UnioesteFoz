//Link da questão: https://codeforces.com/contest/863/problem/B

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n; n *= 2;
    vector<int> p(n);

    for(int i=0;i<n;i++) cin >> p[i];

    sort(all(p));
    int ans = 1e8;

    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){

            int temp = 0;

            for(int k=0;k<n-1;k++){

                if(k == i or k == j) continue;

                temp += abs(p[k] - p[k+1]);
                k++;
            }

            ans = min(ans, temp);
        }
    }

    cout << ans << endl;
}

signed main(){

    joaobobao;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}
