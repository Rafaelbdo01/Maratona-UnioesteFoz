//Link da questão: https://codeforces.com/problemset/problem/2204/C
//Tags: math, number theory
//Rating: 1000

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int a, b, c, m; cin >> a >> b >> c >> m;
    int ab = m / (abs((a*b))/gcd(a,b)), ac = m / (abs((a*c))/gcd(a,c)), bc = m / (abs((c*b))/gcd(c,b)), abc = m / (abs((c*(abs((a*b))/gcd(a,b))))/gcd(abs((a*b))/gcd(a,b),c));
    ab -= abc; ac -= abc; bc -= abc;

    cout << ((m/a - (ab + ac + abc)) * 6) + ((ab+ac) * 3) + abc * 2 << " ";
    cout << ((m/b - (ab + bc + abc)) * 6) + ((ab+bc) * 3) + abc * 2 << " ";
    cout << ((m/c - (ac + bc + abc)) * 6) + ((ac+bc) * 3) + abc * 2 << endl;
}

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}