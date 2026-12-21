//Link da questão: https://codeforces.com/gym/106730/problem/K

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define fastio cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    vector<string> s(n);
    vector<int> alf(n, 0);

    for(int i=0;i<n;i++) cin >> s[i];

    for(int i=0;i<n;i++){

        for(auto c : s[i]) alf[i] ^= (1 << (c - 'a'));
    }

    map<int, pair<int,int>> m;

    int lowb = n/2, maxb = n - (n/2);

    for(int i=0;i<(1<<lowb);i++){
        
        int tam = 0, x = 0;

        for(int j=0;j<lowb;j++){
            if(i & (1 << j)){

                tam += s[j].size();
                x ^= alf[j];
            }
        }

        if(!m.count(x) or tam > m[x].first) m[x] = {tam, i};
    }

    int maior = 0, idx1, idx2;

    for(int i=0;i<(1<<maxb);i++){
        
        int tam = 0, x = 0;

        for(int j=0;j<maxb;j++){
            if(i & (1 << j)){

                tam += s[lowb + j].size();
                x ^= alf[lowb + j];
            }
        }

        if(m.count(x))
            if(m[x].first + tam > maior){
                maior = m[x].first + tam;
                idx1 = m[x].second; idx2 = i;
            }

        for(int j=0;j<26;j++){

            int a = (x ^ (1 << j));

            if(m.count(a)){
                if(m[a].first + tam > maior){
                    maior = m[a].first + tam;
                    idx1 = m[a].second; idx2 = i;
                }
            }
        }
    }

    string ans = "";

    for(int i=0;i<lowb;i++){
        if(idx1 & (1 << i)) ans += s[i];
    }
    for(int i=0;i<maxb;i++){
        if(idx2 & (1 << i)) ans += s[lowb + i];
    }

    if(ans == "") cout << "impossible\n";

    else{
        cout << "possible\n" << ans << endl;
    }
}

signed main(){

    fastio;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}
