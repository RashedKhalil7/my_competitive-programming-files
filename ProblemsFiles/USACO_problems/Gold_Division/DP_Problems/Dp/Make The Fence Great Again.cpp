#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =300005;
const ll inf = 1e18;
// product any coprime with n produces integer coprime with n fact.

ll n ,a[N] , b[N]; 
ll DP[N][3];

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int testCase ; cin >>testCase;	
    while(testCase--){
    	cin >> n;
    	for(int i =0 ;i< n; i++)cin >> a[i] >> b[i];
    	for(int i =0 ;i< n;i++)for(int j =0 ;j <3;j++)DP[i][j] =inf;
    	for(int i =0 ;i< 3 ;i++)DP[0][i] = b[0]*i;
    	
    	for(ll i =1 ;i < n; i++){
    		for(ll j =0 ;j <3 ;j++){
    			for(ll k =0 ;k <3 ;k++){
    				if(a[i]+k==a[i-1]+j)continue;
    				DP[i][k] = min(DP[i][k] , DP[i-1][j]+b[i]*k);
    			}
    		}
    	}
    	ll ans =inf;
    	for(ll i =0 ;i <3;i++)ans =min(ans, DP[n-1][i]);
    	cout <<ans<<"\n";
    	
    }
   
}