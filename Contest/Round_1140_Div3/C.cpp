//Link da questão: 

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n, x; cin >> n >> x;
    vector<int> num(n);

    for(int i=0;i<n;i++) cin >> num[i];

    string ans;

    for(int i=0;i<n;i++){

        ans += '-';
    }

    int last = -10000;

    for(int i=0;i<n;i++){

        vector<int> o = {num[i], num[i] + x, num[i] * x};
        sort(all(o));

        bool achou = false;

        for(auto a : o){

            if(a >= last){

                last = a;
                achou = true;

                if(a == num[i] + x) ans[i] = '+';
                else if(a == num[i] * x) ans[i] = '*';
                break; 
            }
        }

        if(!achou){

            cout << "-1\n";
            return;
        }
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
