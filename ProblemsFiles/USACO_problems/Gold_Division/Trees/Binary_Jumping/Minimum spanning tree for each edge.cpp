#include<bits/stdc++.h>

using namespace std;


#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template<typename T>

using orderedMultiset = tree<T ,null_type,less_equal<T>, rb_tree_tag,tree_order_statistics_node_update>;
    
typedef tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset;
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)


#define ll long long
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
typedef priority_queue<int> pq_max;
typedef priority_queue<int, vector<int>, greater<int>> pq_min;

const int MAXN = 200005 , LOG = 20 , INF = 1e9 , MOD = 1e9 + 7;//998244353 1e9 + 7
const ll inf = 1e18;
int dx[] = {1 , -1 , 0 , 0 ,1 , -1 , 1 , -1};
int dy[] = {0 , 0 , 1 , -1 ,1 , -1 , -1 , 1};

// fast power
long long binpow(long long a, long long b , long long MOD) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2 , MOD);
    if (b % 2)
        return res%MOD* res%MOD * a%MOD;
    else
        return res%MOD* res%MOD;
}
int mul(ll a, ll b) {
    return (1LL * a * b) % MOD;
}
 
int add(ll a, ll b) {
    int s = (a+b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int sub(ll a, ll b) {
    int s = (a+MOD-b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int po(ll a, ll deg)
{
    if (deg==0) return 1;
    if (deg%2==1) return mul(a, po(a, deg-1));
    int t = po(a, deg/2);
    return mul(t, t);
}
 
int inv(ll n)
{
    return po(n, MOD-2);
}
 

const int LIM = 2e6 + 5;
 
vector<int> facs(LIM), invfacs(LIM);
 
void init()
{
    facs[0] = 1;
    for (int i = 1; i<LIM; i++) facs[i] = mul(facs[i-1], i);
    invfacs[LIM-1] = inv(facs[LIM-1]);
    for (int i = LIM-2; i>=0; i--) invfacs[i] = mul(invfacs[i+1], i+1);
}
 
int nCr(int n, int k)
{
    if (n<k) return 0;
    if (n<0 || k<0) return 0;
    return mul(facs[n], mul(invfacs[k], invfacs[n-k]));
}

int nPr(int n, int k)
{
    if (n<k) return 0;
    if (n<0 || k<0) return 0;
    return mul(facs[n],invfacs[n-k]);
}

int gcd(int a , int b){
	if(a == 0)return 0;
	if(b == 0)return 1;
	

	if(a >=b){
		int r = a%b;
		int k = a/b;
		if(k%2 == 1){
			return gcd(b , r) + k + k /2;
		}
		else return gcd(r , b) + k + k /2;
	}
	return 1 + gcd(b , abs(a - b));
}

//UnionFind Data Structure 
struct DSU {
    vector<ll> p, sz , maxm;
 
    DSU(int N) {
        p.resize(N + 1);
        iota(p.begin(), p.end(), 0);
        sz.resize(N + 1, 1);
        maxm.resize(N+1);
        iota(maxm.begin() , maxm.end() ,0);
    }
 
    int get(int u) {
        return p[u] = (u == p[u] ? u : p[u] = get(p[u]));
    }
    bool unite(int u, int v) {
        u = get(u);
        v = get(v);
 
        if (u == v)
            return false;
 
        if (sz[u] < sz[v])
            swap(u, v);
 
        p[v] = u;
        sz[u] += sz[v];
        maxm[u] = max(maxm[v],maxm[u]);
 
        return true;
    }
};
 
vector<pair<int , int > > adj[MAXN];
 
int up[MAXN][LOG+1] , lifting[MAXN][LOG+1];
 
int tin[MAXN] , tout[MAXN] , dist[MAXN];
 
int timer =0;
 
void dfs(int v , int p , int w = 0 , int d = 0){
	
	tin[v] = ++timer;
	up[v][0] = p;
	lifting[v][0] = w;
	dist[v] = d;
	// dp_path[v] = 0;	
	for(int i =1 ;i <=LOG ;i++){
		up[v][i] = up[up[v][i-1]][i-1];
		lifting[v][i] = max(lifting[v][i-1] , lifting[up[v][i-1]][i-1]);
	}
	
	for(auto it : adj[v]){
		int to = it.first , w = it.second;
		if(to != p){
			dfs(to , v , w , d+1);
		}
	}
	
	tout[v] =++timer;
}
 
bool is_ancestor(int u , int v){
	return tin[u] <= tin[v] && tout[u] >=tin[v];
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
 
int jumb(int x , int k){
	int mx =0;
	for(int i =0 ;i <= LOG ;i++){
		if(k &(1 << i)){
			mx = max(mx , lifting[x][i]) ;
			x = up[x][i];
		}
	}
	return mx;
}

void solve(){
	int n , m ; cin >> n >> m;
	vector<array<int , 3 > > edges;
	for(int i =0 ;i < m;i++){
		int u , v , w;
		cin >> u >> v >> w;
		edges.push_back({w , u , v});
	}
	
	vector<int> ord(m);
	iota(ord.begin() , ord.end() , 0);
	
	sort(ord.begin() , ord.end() , [&](int i ,int j){return edges[i][0] < edges[j][0];});
		
	DSU dsu(n);
	
	vector<bool> used(m);
	ll sum = 0;
	for(int i =0 ;i < m;i++){
		auto [w , u , v] = edges[ord[i]];
		if(dsu.unite(u , v)){
			used[ord[i]] = 1;
			sum +=w;
			adj[u].push_back({v,  w});
			adj[v].push_back({u , w});
		}
	}
	
	dfs(1 , 1);
	
	for(int i = 0 ;i < m;i++){
		auto [w , v , u] = edges[i]; 
		if(used[i]){
			cout << sum <<"\n";
			continue;
		}
		int l = LCA(v,  u);
		int dv = dist[v] - dist[l];
		int du = dist[u] - dist[l];
		ll temp = sum - max(jumb(v , dv) , jumb(u , du));
		cout << temp + w<<"\n";
	}
}

// a is the len of the max diameter;
// the shortest diameter is len(a + 1)/2 

void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

int main(){
	
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    // setIO("cowland");
    // init();
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}