//Link da questão: https://usaco.org/index.php?page=viewproblem2&cpid=941

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n; cin >> n;
    vector<vector<string>> temp(n);
    map<string,set<int>> m;


    for(int i=0;i<n;i++){

        int k; string s;
        cin >> k;

        if(k != 0){
            for(int j=0;j<k;j++){

                cin >> s;
                temp[i].pb(s);            
            }
        }
    }

    for(int i=0;i<n;i++){

        if(temp[i].empty()) continue;
        for(auto a : temp[i]){

            auto it = m.find(a);
            if(it == m.end()) m.insert({a, {i}});
            else m.at(a).insert({i});
        }
    }

    for(auto [s, v] : m){
        for(auto n : v){
            vector<string> sc1 = temp[n];

            for(auto [s2, v2] : m){
                if(s2 == s) continue;

                for(auto n2 : v2){
                    vector<string> sc2 = temp[n2];

                    bool q3 = false;
                    for(auto i : sc1){
                        bool q2 = true;
                        for(auto j : sc2){

                            if(i == j) {q2 = false; q3 = true;}
                        }

                        if(q2 and q3){

                            bool q1 = true;

                            for(auto j : sc2){
                                q1 = true;
                                for(auto k : sc1){

                                    if(j == k){

                                        q1 = false;
                                        break;
                                    }
                                }
                            }

                            if(q1){

                                cout << "no\n";
                                return;
                            }
                        }
                    }
                }
            }
        }
    }

    cout << "yes\n";
}

signed main(){

    freopen("evolution.in", "r", stdin);
    freopen("evolution.out", "w", stdout);

    joaobobao;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}
