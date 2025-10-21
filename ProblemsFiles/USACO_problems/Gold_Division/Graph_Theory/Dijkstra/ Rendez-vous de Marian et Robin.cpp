#include<bits/stdc++.h>
 
using namespace std;
 
 
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds; 
  
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update> 
  
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)
 
 
#define ll long long
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
typedef priority_queue<int> pq_max;
typedef priority_queue<int, vector<int>, greater<int>> pq_min;
 
const int MAXN = 200005, INF = 1e9 , MOD = 998244353;//998244353 1e9 + 7
const ll inf = 1e18;
const double eps = 1e-6;
int dx[] = {1 , -1 , 0 , 0 ,1 , -1 , 1 , -1};
int dy[] = {0 , 0 , 1 , -1 ,1 , -1 , -1 , 1};
// bit count
int cbit(ll x){
	return __builtin_popcountll(x);
}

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
ll mul(ll a, ll b) {
    return (1LL * a%MOD * b%MOD) % MOD;
}
 
ll add(ll a, ll b) {
    ll s = (a%MOD+b%MOD)%MOD;
    return s;
}
 
ll sub(ll a, ll b) {
    ll s = (a+MOD-b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
ll po(ll a, ll deg)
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
 
// https://discuss.codechef.com/t/segment-tree-problems-of-codeforces-edu-with-code-and-some-explanation/82461/5
// https://docs.google.com/document/d/1E8j0FCoNbdptnaPxwmeaRqp6UkTGPg-6NUjLGJDNGMI/edit


struct DSU {
    vector<int> p, sz;
    int component = 0;
 
    DSU(int N) {
        p.resize(N + 1);
        iota(p.begin(), p.end(), 0);
        sz.resize(N + 1, 1);
        component = N;
    }
 
    int get(int u) {
        return u == p[u] ? u : p[u] = get(p[u]);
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
        component--; 
        return true;
    }
    
};


// Solution part

class FenwickTree {
public:
    vector<int> BIT;
    int size;

    FenwickTree(int n) : size(n), BIT(n + 1, 0) {}

    void add(int index, int delta) {
        for (++index; index <= size; index += index & -index)
            BIT[index] += delta;
    }

    int sum(int l, int r) {
        return query(r) - query(l - 1);
    }

    int query(int index) {
        int sum = 0;
        for (++index; index > 0; index -= index & -index)
            sum += BIT[index];
        return sum;
    }
};

//https://codeforces.com/blog/entry/94447
//https://marisaoj.com/module/15
//https://study.com/academy/lesson/building-an-alu-using-logisim.html

class TrieNode{
public:
	TrieNode* child[2];
	int idx;
	TrieNode(){
		child[0] = child[1] = nullptr;
		idx = -1;
	}
};

class Trie{
public:
	TrieNode* root ;
	
	Trie(){
		root = new TrieNode();
	}
	
	void insert(int num , int id){
		
		TrieNode* node = root;
		for(int i =31 ;i >=0 ;i--){
			int xbit = (num >> i) & 1;
			if(node->child[xbit] == nullptr){
				node->child[xbit] = new TrieNode();
			}
			node = node->child[xbit];
			node->idx = id;	
		}
	}
	
	int query(int x , int k){
		
		TrieNode* node = root;
		int best = -1;
		
		for(int i = 31 ;i>=0 ;i--){
			int xbit = (x >> i) &1;
			int kbit = (k >> i) &1;
			if(kbit == 0 && node->child[xbit ^ 1]!=nullptr){
				best = max(best , node->child[xbit ^ 1]->idx);
			}
			
			if(kbit)xbit^=1;
			if(node->child[xbit]==nullptr)break;
			node = node->child[xbit];
			if(i == 0)best = max(best , node->idx);
		}
		return best;
	}
};

// reset globle data structures
// __builtin_ctz(x) find the number of consecutive zero bit on begin of number
// x = 1100101000 , __builtin_ctz(x) = 3
//pq_max pq_min 

// count all i^i from 1 to n
ll get(ll n ){
	return mul(mul(n , mul((n + 1),(2*n+1))) , inv(6));
}



int ffact[10004];
void fastf(){
	for(int i=2 ;i <10004;i++){
		if(ffact[i]==0)
			for(int j = i ;j<10004;j+=i){
				ffact[j] = i;
			}
	}
}


void solve(){
	int n , m , h;cin >> n >> m >> h;
	vector<pair<int ,ll > > adj[n + 1];
	vector<ll>H(n + 1);
	
	for(int i =0 ;i <h ;i++){
		int x ;cin >> x;
		H[x] = 1;
	}
	for(int i =0 ;i <m ;i++){
		int u , v;
		ll w;
		cin >> u >> v >> w;
		adj[u].push_back({v, w});
		adj[v].push_back({u, w});
	}	
	
	// dijkstra
	auto dijkstra = [&](int node){
		vector<vector<ll> > dist(2 , vector<ll>(n + 1 , LLONG_MAX));
		bool used[2][n + 1];
		memset(used , 0 , sizeof used);
		priority_queue<array<ll,  3> > pq;
		pq.push({0 , node , H[node]});
		dist[H[node]][node] = 0;
		while(pq.empty()==false){
			auto [d , u , h] = pq.top();
			pq.pop();
			if(used[h][u])continue;
			used[h][u] = 1;
			d = -d;
			for(auto [v , w] : adj[u]){
				ll w1 = (h==1?w/2:w);
				ll curh = h|H[v];
				
				if(dist[h][v] > d + w1){
					dist[h][v] = d + w1;
					pq.push({-dist[h][v] , v , curh});
				}
			}
		}
		return dist;
	};
	
	vector<vector<ll> > d1 = dijkstra(1);
	vector<vector<ll> > d2 = dijkstra(n);
	if(d2[0][1] == LLONG_MAX && d2[1][1] == LLONG_MAX){
		cout <<"-1\n";
		return;
	}
	
	ll ans = LLONG_MAX;
	for(int i =1 ;i<=n ;i++){
		ans = min(ans , max(min(d1[0][i] , d1[1][i]) , min(d2[0][i] , d2[1][i])));
	}
	cout << ans <<"\n";
	
	
	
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
	cout.tie(nullptr);
    cout << setprecision(10);
    // setIO("Walk");
    // init();
    // fastf();
	int multitest = 1;
	cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}