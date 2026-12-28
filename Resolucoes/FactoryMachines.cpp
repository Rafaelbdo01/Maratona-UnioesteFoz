#include <bits/stdc++.h>
#define int long long
#define pb push_back
#define vi vector<int>
#define pii vector<pair<int, int>>
using namespace std;
 
int n, t;
int arr[200000];
 
bool check(int mid){
    int sum = 0;
    for(int i=0;i<n;i++){
        if(sum >= t){
            return true;
        }
        sum += mid / arr[i];
    }
    return sum >= t;
}
 
signed main(){
    cin.tie(0) -> sync_with_stdio(0);
 
    cin >> n >> t;
 
    int ans = 0;
    int lo = 1, hi = 1e18;
 
    for(int i=0;i<n;i++){
        cin >> arr[i];
    }
 
    while(lo <= hi){
        int mid = lo + (hi - lo) / 2;
        
        if(check(mid)){
            ans = mid;
            hi = mid - 1;
        }
 
        else{
            lo = mid + 1;
        }
    }
    
    cout << ans << endl;
}
