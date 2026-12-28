//Link da questão: https://codeforces.com/problemset/problem/2092/B
//Tags: brute force, constructive, algorithms, implementation, math
//Rating: 1000

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    string a, b; cin >> a >> b;

    int c1 = 0, c2 = 0;

    for(int i=0;i<n;++i){

        if((i & 1)){
            c2+=a[i]=='0';
            c1+=b[i]=='0';
        }
        else{
            c1+=a[i]=='0';
            c2+=b[i]=='0';
        }
    }

    if(c1 >= (n+1)/2 and c2 >= n/2) cout << "YES\n";
    else cout << "NO\n";
}

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}