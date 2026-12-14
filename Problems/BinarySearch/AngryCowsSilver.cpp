//Link da questão: https://usaco.org/index.php?page=viewproblem2&cpid=594

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

int testa(int x, int k, int n, vector<int> num){

    int range = 0;

    for(int i=0;i<n;i++){

        if(num[i] <= range) continue;

        if(num[i] > range){
            if(k == 0) return 0;
        }

        int idx = num[i] + x;
        range = idx + x;

        --k;
    }

    return 1;
}

void solve(){

    int n, k; cin >> n >> k;
    vector<int> num(n);

    for(int i=0;i<n;i++) cin >> num[i];
    sort(all(num));

    int low = 0, mid, high = 1e18;
    while(low <= high){

        mid = low + (high - low) / 2;
        //cout << mid << endl;

        if(testa(mid, k, n, num)) high = mid - 1;
        else low = mid + 1;
    }

    cout << low + (high - low) / 2 << endl;
}

signed main(){

    freopen("angry.in", "r", stdin);
    freopen("angry.out", "w", stdout);

    joaobobao;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}
