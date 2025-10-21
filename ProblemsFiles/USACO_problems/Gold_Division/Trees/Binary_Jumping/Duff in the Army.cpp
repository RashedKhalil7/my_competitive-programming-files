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

const int N = 100005 , LOG = 18;
vector<int> adj[N] , City[N] , min_path[N][LOG+1];
int up[N][LOG+1] , tin[N] , tout[N] , dist[N] , timer ;

int a = 10;
vector<int> combine(vector<int> a1 , vector<int> a2){
	for(auto it : a2)a1.push_back(it);
	sort(a1.begin() , a1.end());
	a1.erase(unique(a1.begin() , a1.end()) , a1.end());
	while(sz(a1) > a)a1.pop_back();
	return a1;
}

void dfs(int v  , int p , int d = 0){
	
	tin[v] = ++timer;
	dist[v] = d;
	up[v][0] = p;
	min_path[v][0] = combine(min_path[v][0] ,City[v]);
	for(int i =1 ;i <= LOG ;i++){
		up[v][i] = up[up[v][i-1]][i-1];
		min_path[v][i] = combine(min_path[v][i-1] , min_path[up[v][i-1]][i-1]);
	}

	for(auto to : adj[v]){
		if(to != p)
			dfs(to , v , d+1);
	}
	
	tout[v] = ++timer;
	
	
		
}

bool is_ancestor(int v , int u){
	return tin[v] <= tin[u] && tout[u] <=tout[v];
}


int LCA(int u , int v){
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

vector<int> lifting(int v , int k){
	vector<int> ans ;
	for(int i =0 ;i <=LOG ;i++){
		if(k & (1 << i)){
			ans = combine(ans , min_path[v][i]);
			v = up[v][i];
		}
	}

	return ans;
}

void solve()
{
	int n , m , q;
	cin >> n >> m >> q;
	for(int i =1 ;i < n ;i++){
		int u , v ;cin >> u>>v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	
	for(int i =1 ;i <= m ;i++){
		int c ; cin >> c;
		City[c].push_back(i);
	}
	for(int i =1 ; i <= n ;i++){
		sort(City[i].begin() , City[i].end());
		while(sz(City[i]) > 10)City[i].pop_back();
	}
	
	dfs(1 ,1);
	while(q--){
		int u , v;
		cin >> u >> v >> a;
		int lca = LCA(u , v);
		int d1 = dist[u] - dist[lca] , d2 = dist[v] - dist[lca];
		vector<int> ans = combine(lifting(u , d1) , lifting(v , d2));
		ans = combine(ans , min_path[lca][0]);
		cout << sz(ans)<<" ";
		for(auto it : ans)cout <<it <<" ";
		cout <<"\n";
		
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