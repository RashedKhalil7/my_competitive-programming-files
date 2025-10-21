#include <bits/stdc++.h>
 
using namespace std;
 
#define ll long long 
#define sz(x) int(x.size())
#define Rashed_To_Get_Accepted ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
const int MOD =998244353;  // 1e9+7 ,998244353;
 
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)
 
// iota(a.begin() , a.end() , x) , x here means start int
 
// sort(ord.begin(), ord.end(), [&cnt](int x, int y){
	// return cnt[x] > cnt[y];
// });
// stoi(str) to convert string to int  
// dp?, graph?, bs on answer?, stupid observation? parent query binary lifting?
 
int dx[] = {1,  -1  ,0 , 0 , -1 , -1 , 1 , 1};
int dy[] = {0 , 0 , -1 , 1 , 1 , -1 , 1 , -1};
 
const int N = 200005 , LOG = 18;
 
int up[N][LOG+1];
vector<int> adj[N];
int tin[N] , tout[N] , dist[N];
int timer =0;
void dfs(int v , int p , int d = 0){
	tin[v] = ++timer;
	up[v][0] = p;
	dist[v] = d;
	
	for(int i =1 ;i <=LOG ;i++){
		up[v][i] = up[up[v][i-1]][i-1];
	}
	
	for(auto to : adj[v]){
		if(to != p)
			dfs(to , v , d+1);
	}
	
	tout[v] =++timer;
}
 
bool is_ancestor(int u , int v){
	return tin[u] <= tin[v] && tout[u] >=tin[v];
}
 
int lca(int u , int v){
	if(is_ancestor(u , v))
		return u;
	if(is_ancestor(v , u))
		return v;
		
	for(int i = LOG ;i >=0 ;i--){
		if(!is_ancestor(up[u][i] , v))
			u = up[u][i];
	}
	return up[u][0];
}
 
int dis(int u , int v){
	return dist[v] + dist[u] - 2*dist[lca(u,v)];
}
void solve()
{
	int n , q ; cin >> n >> q;
	for(int i =1 ;i <n ;i++){
		int u , v; 
		cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
	dfs(1 ,1);
	while(q--){
		int u , v ;cin >> u >> v;
		cout << dis(u,v)<<"\n";
	}
}
 
 
int main(){
	
	Rashed_To_Get_Accepted
	int tc;
	tc = 1;
	// cout << fixed << setprecision(6);
	// cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
	
}	