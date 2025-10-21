#include<bits/stdc++.h>

using namespace std;
#define sz(x) int(x.size())

const int MAXN = 150005;
vector<bool>vis(MAXN);
vector<int>adj[MAXN] , parent(MAXN);

int st =0 , ds =-1;
void dfs(int v , int dist , int p = -1){
	if(ds == dist)st = max(st , v);
	if(ds < dist){
		ds = dist;
		st = v;
	}
	for(auto u : adj[v]){
		if(vis[u] || u==p)continue;
		dfs(u , dist + 1 , v);
		parent[u] = v;
	}
}
vector<vector<int> > ans;
void call(int v){
	int en = 0 ;
	ds = -1;
	st = v;
	dfs(v , 0);
	en = st;
	ds = -1;
	parent[en] = -1;
	dfs(en ,0);
	vector<int> path;
	int x = st;
	while(st!=-1){
		path.push_back(st);
		st = parent[st];
	}
	ans.push_back({sz(path) , max(x , en)+1 , min(x , en)+1});
	for(auto it : path)vis[it] = 1;
	for(auto it : path){
		for(auto nd : adj[it])if(!vis[nd])call(nd);
	}
	
}
void solve(){
	int n ; cin >> n;
	for(int i =0 ;i < n;i++){
		adj[i].clear();
		vis[i] = 0;
		parent[i] = -1;
	}
	ans.clear();
	for(int i = 1 ;i < n; i++){
		int u , v;cin >>u >>v;
		adj[--u].push_back(--v);
		adj[v].push_back(u);
	}
	call(0);
	
	sort(ans.begin() , ans.end() , greater());
	for(auto it : ans){
		for(auto x : it)cout << x<<" ";
	}
	cout <<"\n";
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