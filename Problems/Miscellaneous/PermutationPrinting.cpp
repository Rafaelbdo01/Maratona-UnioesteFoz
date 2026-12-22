//Link da questão: https://codeforces.com/problemset/problem/1930/B

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;

    if(n == 3){

        cout << "1 2 3\n";
        return;
    }
    
    queue<int> menores;
    stack<int> maiores;

    for(int i=1;i<=n;i++){

        maiores.push(i);
        menores.push(i);
    }

    bool last = 0;
    vector<int> ans;

    for(int i=1;i<=n;i++){

        if(last == 0){

            int x = maiores.top(); maiores.pop();
            ans.pb(x);
            last = !last;
        }

        else if(last == 1){

            int x = menores.front(); menores.pop();
            ans.pb(x);
            last = !last;
        }
    }

    for(auto a : ans) cout << a << " ";
    cout << "\n";
}

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}
