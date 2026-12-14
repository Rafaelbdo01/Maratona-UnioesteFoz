//Link da questão: https://cses.fi/problemset/task/1085

#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define all(x) x.begin(), x.end()
#define joaobobao cin.tie(0) -> sync_with_stdio(0)

int testa(int alvo, int k, vector<int> num){

    int atual = 0;
    int grupos = 0;

    for(auto a : num){

        if(atual + a > alvo or atual == alvo){
            atual = 0;
            grupos++;
        }

        atual += a;
        if(atual > alvo) return 0;
    }

    if(atual != 0) grupos++;

    if(grupos > k) return 0;
    
    return 1;
}

void solve(){

    int n, k; cin >> n >> k;
    vector<int> num(n);

    for(int i=0;i<n;i++) cin >> num[i];

    int l=0, h = 1e18;
    while(l <= h){

        int mid = l + (h - l)  / 2;

        if(testa(mid, k, num)){

            h = mid - 1;
        }

        else{

            l = mid + 1;
        }
    }

    cout << l + (h-l)/2 << endl;
}

signed main(){
  
    joaobobao;

    int t=1; // cin >> t;

    while(t--) solve();

    return 0;
}
