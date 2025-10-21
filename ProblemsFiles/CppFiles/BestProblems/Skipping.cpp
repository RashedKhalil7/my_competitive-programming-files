#include<bits/stdc++.h>

using namespace std;

void solve(){
	int n ; cin >> n;
	int a[n] ,b[n];
	for(int i =0 ;i < n;i++)cin >> a[i];
	for(int i =0 ;i < n ;i++){cin >>b[i];b[i]--;}
	
	long long dp[n];
	fill(dp , dp+n , LLONG_MAX);
	
	priority_queue<pair<long long , int > , vector<pair<long long , int > > ,greater<pair<long long , int > > > pq;
	pq.push({0 , 0});
	
	while(!pq.empty()){
		auto [W , neg] = pq.top();
		pq.pop();
		if(dp[neg]!=LLONG_MAX)continue;
		dp[neg] = W;
		pq.push({dp[neg] + a[neg] , b[neg]});
		if(neg > 0){
			pq.push({dp[neg] , neg - 1});
		} 
	}
	
	long long ans = 0 , sum =0;
	for(int i =0 ;i <n ;i++){
		sum+=a[i];
		ans = max(ans , sum - dp[i]);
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