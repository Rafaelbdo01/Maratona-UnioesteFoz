//Link da questão: https://codeforces.com/problemset/problem/2292/C
//Nome da questão: Finding Shapes in the Clouds
//Tags: constructive, string, greedy
//Rating: 1000

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    string s; cin >> s;

    if(n % 2 != 0){
        cout << "NO\n";
        return;
    }

    bool o = true;

    for(int i=1;i<n;i++){

        if(s[i-1] == s[i]) o = false;
    }

    if(o){
        cout << "NO\n";
        return;
    }

    cout << "YES\n";
}

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}