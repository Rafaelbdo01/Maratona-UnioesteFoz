//Link da questão: https://codeforces.com/problemset/problem/2217/B
//Nome da questão: Flip the Bit (Easy Version)
//Tags: greedy, implementation
//Rating: 1000

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n, k, s; cin >> n >> k;
    vector<int> num(n);

    for(int i=0;i<n;i++) cin >> num[i];
    cin >> s; s-=1;

    int alvo = num[s], ml = 0, mr = 0, last = alvo;

    for(int i=0;i<=s;i++) if(num[i] != last){last = num[i]; ml++;} last = alvo;
    for(int i=s;i<n;i++) if(num[i] != last){last = num[i]; mr++;}

    int ans = max(ml, mr);
    if(ans % 2 != 0) ans++;

    cout << ans << endl;
}

signed main(){

    fastio;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}