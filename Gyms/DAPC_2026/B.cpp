//Link da questao: https://codeforces.com/gym/106730/problem/B
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fastio cin.tie(0) -> sync_with_stdio(0)

void printar(string m1[], int soma){
    for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(soma){
                    cout << m1[i][j];
                    soma--;
                }else{
                    cout << ".";
                }
            }
            cout << endl;
        }
}

void solve(){

    int x, y; cin >> x >> y;

    if(abs(x-y) >= 2 or x + y > 9){

        cout << "impossible\n";
        return;
    }

    string m1[3] = {"XOX","OXO", "XOX"}, m2[3] = {"OXO","XOX","OXO"}, m3[3] = {"XXO","OXX","XOO"}, m4[3] = {"OOX","XOO","OXX"};

    int soma = x+y;
    if(x>y){
        if(soma == 9){
            printar(m3, soma);
        }else{
            printar(m1, soma);
        }
    }else{
        if(soma == 9){
            printar(m4, soma);
        }else{
            printar(m2, soma);
        }
    }

}

signed main(){

    fastio;

    int t=1; //cin >> t;

    while(t--) solve();
}
