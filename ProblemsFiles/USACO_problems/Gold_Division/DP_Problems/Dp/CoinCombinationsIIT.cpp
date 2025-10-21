// first Loop Coin ; second loop target sum.

#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
const int MOD = 1000000007;
const int N =1000002;
// product any coprime with n produces integer coprime with n fact.

ll DP[N] , Coins[101];
int n , sum;
int main() {
	ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
	cin >> n >> sum;
	DP[0] = 1;
	for(int i =1 ;i<= n; i++)cin >> Coins[i];
	
	for(int c =1 ; c<=n ;c++){
		for(int s =0 ; s<=sum ;s++){
			if(s>=Coins[c]){
				DP[s]+=(DP[s-Coins[c]]%MOD);
			}
			DP[s]%=MOD;
		}
	}
	
	cout <<DP[sum];
}