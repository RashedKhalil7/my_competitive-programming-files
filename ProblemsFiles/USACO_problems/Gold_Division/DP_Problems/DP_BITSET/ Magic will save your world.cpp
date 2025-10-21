#include <bits/stdc++.h>

using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;	// tosnu [nu_s]
typedef tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset;
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)

#define ll long long 
#define sz(x) int(x.size())
#define Rashed_To_Get_Accepted ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
const int MOD =1e9+7;  // 1e9+7 ,998244353;
int cbit(int x){return __builtin_popcount(x);}


// iota(a.begin() , a.end() , x) , x here means start int

// sort(ord.begin(), ord.end(), [&cnt](int x, int y){
	// return cnt[x] > cnt[y];
// });
// stoi(str) to convert string to int  
// dp?, graph?, bs on answer?, stupid observation? parent query binary lifting?

int dx[] = {1,  -1  ,0 , 0 , -1 , -1 , 1 , 1};
int dy[] = {0 , 0 , -1 , 1 , 1 , -1 , 1 , -1};

const int N = 200005 , LOG = 18;


vector<int> adj[N];
int cycle_end , cycle_start;
bool used[N];
int par[N];
bool dfs_cycle(int v, int p = 0) { // passing vertex and its parent vertex
	used[v] = true;
	par[v] = p;
	for (int u : adj[v]) {
		if(u == p) continue; // skipping edge to parent vertex
		if (used[u]) {
			cycle_end = v;
			cycle_start = u;
			return true;
		}
		if (dfs_cycle(u, v))
			return true;
	}
	return false;
}


void bfs(int v , vector<int>& d){
	queue<int > q;
	q.push(v);
	d[v] = 0;
	while(q.empty() == false){
		int u = q.front();
		q.pop();
		for(auto to : adj[u]){
			if(d[to]==-1){
				d[to] = d[u] + 1;
				q.push(to);
			}
		}
	}
	
}
void solve()
{
	int w , f;
	cin>>w>>f;
	int n ; cin >>n;
	vector<int> s(n);
	int sums = 0;
	for(int i =0 ;i < n ;i++){
		cin >> s[i];
		sums+=s[i];
	}
	
	bitset<1000001> dp;
	
	dp.set(0);
	
	for(int i =0 ;i < n ;i++){
		dp |=dp << s[i];
	}
	
	int ans =INT_MAX ;
	for(int i =0 ;i < 1000001; i++){
		if(dp[i]){
			ans = min(ans , max( (i + w - 1)/w , (sums-i + f -1)/f));
		}
	}
	
	cout << ans <<"\n";
}

int main(){
	
	Rashed_To_Get_Accepted
	int tc;
	tc = 1;
	// cout << fixed << setprecision(6);
	cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
	
}	