#include<bits/stdc++.h>

using namespace std;
#define sz(x) int(x.size())
const int MOD = 1000000007;

int add(int x , int y){
	return (x + y)%MOD;
}
void solve(){
	int n , k;
	cin >> n >> k;
	int a[n];
	for(int i =0 ;i < n;i++)cin >> a[i];
	
	int dp[n + 1][64];
	memset(dp , 0 , sizeof dp);
	
	for(int i =0 ;i < n;i++){
		for(int j =0 ;j <64 ;j++){
			dp[i + 1][j] += dp[i][j];
			dp[i+1][j&a[i]] = add(dp[i+1][j&a[i]] , dp[i][j]);
		}
		dp[i+1][a[i]]++;
	}
		
	int ans = 0;
	for(int i =0 ;i <64 ;i++){
		if(__builtin_popcount(i) == k)
			ans = add(ans ,dp[n][i]);
	}
	
	cout << ans<<"\n";
}
	
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int tc = 1;
	cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}