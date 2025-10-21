#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
#define ll long long 

typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;

const int N = 1e5+5;
const ll mod = 1e9+7;

int n , sum=0;
vector<int> v;
int dp[101][N];

int dfs(int i , int s){
	if(i==n){
		if(s>=sum)return s;
		return 1e9;
	}
	if(dp[i][s]!=-1)return dp[i][s];
	dp[i][s] = min(dfs(i+1,s+v[i]) , dfs(i+1 , s));
	return dp[i][s];
}

void solve(){
	cin >>n;
	v.resize(n);
	for(auto &x:v)cin >>x;
	int t = accumulate(v.begin(), v.end() , 0);
	sum= t/2;
	memset(dp,-1,sizeof dp);
	int ans = dfs(0 , 0);
	cout << max(ans, t- ans);
}

int main(){
	ios_base::sync_with_stdio(false);
	solve();
	return 0;
}