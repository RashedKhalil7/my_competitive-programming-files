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

const int MAXN = 200005 , INF = 1e9 , MOD = 1e9 + 7;//998244353 1e9 + 7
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

/*
auto fun = [&](){
	
};
*/

int T[8*MAXN];


void update(int p ,int pos , int l ,int r , int val){
	if(l == r){
		T[p] =val;
		return;
	}
	int mid = (l+r)/2;
	if(pos<=mid){
		update(2*p+1 , pos , l , mid , val);
	}
	else update(2*p+2 , pos , mid+1 ,r , val);
	T[p] = T[2*p+1] ^ T[2*p+2];
}

int query(int p , int l , int r ,int qs ,int qe){
	if(l > qe || r <qs)return 0;
	else if(qs<=l && r <=qe)return T[p];
	int mid = (l+r)/2;
	return query(2*p+1 ,l , mid , qs ,qe) ^ query(2*p+2 , mid+1 ,r ,qs ,qe);
}

vector<int> adj[MAXN];

int st[2 * MAXN] , value[MAXN] , en[2 * MAXN];
int timer;
void dfs(int u , int p){
	st[u] = timer++;
	
	for(auto v : adj[u]){
		if(v == p)continue;
		dfs(v , u);
	}
	en[u] = timer++;
}

const int LOG = 18;
 
int up[MAXN][LOG+1];
int tin[MAXN] , tout[MAXN] , dist[MAXN];

void dfs_LCA(int v , int p , int d = 0){
	tin[v] = ++timer;
	up[v][0] = p;
	dist[v] = d;
	
	for(int i =1 ;i <=LOG ;i++){
		up[v][i] = up[up[v][i-1]][i-1];
	}
	
	for(auto to : adj[v]){
		if(to != p)
			dfs_LCA(to , v , d+1);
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
void solve(){
	
	int N , q;
	cin >> N >> q;
	for(int i =0 ;i<N;i++)cin >> value[i];
	for(int i =1; i<N ;i++){
		int a ,b;
		cin >> a >>b;
		a--;
		b--;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	
	dfs(0 , -1);
	timer = 0;
	dfs_LCA(0 , 0);
	for(int i =0 ; i < N ;i++){
		update(0 , st[i] , 0 , 2 * N - 1 , value[i]);
		update(0 , en[i] , 0 , 2 * N - 1 , value[i]);
	}
	
	
	while(q--){
		int type;
		cin >> type;
		if(type == 1){
			int pos , val;
			cin >> pos >> val;
			update(0 , st[pos - 1] ,0 ,2 * N - 1, val);
			update(0 , en[pos - 1] ,0 ,2 * N - 1, val);
			value[pos - 1] = val;
		}
		else{
			int u , v;
			cin >> u >> v;
			u--;v--;
			int l = lca(v , u);
			int u_val = query(0 , 0 , 2 * N - 1 , 0 , st[u]);
			int v_val = query(0 , 0 , 2 * N - 1 , 0 , st[v]);
			int lca_val = query(0 , 0 , 2 * N - 1 , 0 , st[l]);
			// cout << u_val <<" "<<v_val <<" "<<lca_val<<"\n";
			int ans = (u_val ^ lca_val) ^ (v_val ^ lca_val);
			cout << (ans^value[l]) <<"\n";
		}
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
    setIO("cowland");
    // init();
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}