#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
#define ll long long 

typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;

const int N = 1e5+5;
const ll mod = 1e9+7;
ll n ; 			
vector<ll> v[2] ; 
ll dp[2][N] ; 
ll dfs(ll x, ll row){
	if ( x >= n ){
		return 0 ; 
	}
	if ( dp[row][x] != -1 ) return dp[row][x] ; 
	ll choice1 = 0 ; 
	choice1 = v[row][x] + dfs(x+2,row) ; 
	ll choice2 = 0 ; 
	choice2 = v[row][x] + dfs(x+1,row^1) ; 
	ll choice3 = 0 ; 
	choice3 = v[row][x] + dfs(x+2,row^1) ;
	dp[row][x] = max({choice1,choice2,choice3}) ; 
	return dp[row][x] ; 
}
void solve(){
	cin >>n;
	v[0].resize(n);
	v[1].resize(n);
	for(int i=0;i<2;i++){
		for(int j=0;j<n;j++){
			cin >> v[i][j];
		}
	}
	memset(dp, -1 ,sizeof dp);
	ll ans = max(max(dfs(0,1) , dfs(0,0)) , max(dfs(1,0) , dfs(1,1)));
	cout << ans <<endl;
}

int main(){
	ios_base::sync_with_stdio(false);
	solve();
	return 0;
}