//Link da questão: https://usaco.org/index.php?page=viewproblem2&cpid=1203

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

void solve(){

    int n, maior = 0; cin >> n;
    int psum = 0;
    vector<int> num(n);
    for(int i=0;i<n;i++){

        cin >> num[i];
        maior = max(maior, num[i]);
        psum += num[i];
    }

    if(maior == 0){cout << "0\n"; return;}

    for(int i=maior;i<=psum;i++){

        if(i != 0 and psum % i != 0) continue;

        if(i == 0){

            cout << "0\n";
            return;
        }

        int count = 0;
        int blocks = 0;
        bool achei = true;

        for(int j=0;j<n;j++){

            count += num[j];

            if(count == i) {count = 0; blocks++;}

            else if(count > i){
                achei = false;
                break;
            }
        }

        if(achei){
            
            cout << n - blocks << endl;
            return;
        }
    }

    cout << "-1\n";
    return;
}

signed main(){

    joaobobao;

    int t=1; cin >> t;

    while(t--) solve();

    return 0;
}
