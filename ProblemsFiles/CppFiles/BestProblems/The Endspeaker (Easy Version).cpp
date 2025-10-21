#include<bits/stdc++.h>

using namespace std;
#define sz(x) int(x.size())

const long long inf = 1e15;
void solve(){
	int n ,m ;
	cin >>n >> m;
	vector<int> a(n) , b(m);
	for(int i =0 ;i < n;i++)cin >> a[i];
	for(int i =0 ;i < m ;i++)cin >> b[i];
	
	long long pre[n + 1];
	pre[0] = 0;
	for(int i =0 ;i <n ;i++)pre[i + 1] = (pre[i] + a[i]);
	
	vector<vector<long long > > dp(n + 1 ,vector<long long >(m , inf));
	dp[0][0] = 0;
	for(int k = 0 ;k < m ;k++){
		for(int i =0 ;i <n ;i++){
			int r = upper_bound(pre , pre+n+1 , pre[i] + b[k]) - pre;
			dp[r-1][k] = min(dp[r-1][k] , dp[i][k] + (m-k-1));
			if(k + 1 < m)dp[i][k + 1] = dp[i][k];		
		}
	}
	
	
	long long ans = inf;
	for(int i = 0 ;i < m;i++)ans = min(ans,  dp[n][i]);
	
	cout <<(ans == inf?-1:ans)<<"\n";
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