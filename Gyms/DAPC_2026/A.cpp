//Link da questao: https://codeforces.com/gym/106730/problem/A
#include <bits/stdc++.h>
using namespace std;
#define pb push_back()
#define all(x) x.begin(), x.end()
#define int long long
#define sz(a) ((int) (a).size())
#define fastio cin.tie(0) -> sync_with_stdio(0)

map<string, int> mp;
map<string,string> mp2;

bool isvogal(char c){

    char vogais[5] = {'a', 'e', 'i', 'o', 'u'};

    for(auto a : vogais){

        if(a == c) return 1;
    }

    return 0;
}

void insert_mask(string &s, int mask){

    string s2;
    int cy = 0;

    for(auto &i : s){

        if(isvogal(i)) s2 += 'a';
        else if(i == 'y'){
            if((mask >> cy) & 1) s2 += 'a';
            else s2 += 'y';

            cy++;
        }

        else s2 += i;
    }

    mp[s2]++;
    mp2[s2] = s;
}

void insert(string &s){

    int cy = 0;
        
    for(int j=0;j<sz(s);j++){

        if(s[j] == 'y') cy++;
    }

    for(int i=0;i<(1 << cy);i++) insert_mask(s, i);
}

void solve(){

    int n, q; cin >> n >> q;

    for(int i=0;i<n;i++){

        string s; cin >> s;

        insert(s);
    }

    for(int i=0;i<q;i++){
        
        int m; cin >> m;
        bool amb = 0, imp = 0;
        vector<string> t(m);

        for(int j=0;j<m;j++){

            string s; cin >> s;

            if(!mp[s]) imp = 1;

            else if(mp[s] > 1) amb = 1;

            else t[j] = mp2[s];
        }

        if(imp) cout << "impossible\n";
        else if(amb) cout << "ambiguous\n";
        
        else{

            cout << "possible ";
            for(auto s : t) cout << s << " ";
            cout << endl;
        }
    }
}

signed main(){

    fastio;

    int t=1; //cin >> t;

    while(t--) solve();
}
