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
    vector<ll> p, sz;
 
    DSU(int N) {
        p.resize(N + 1);
        iota(p.begin(), p.end(), 0);
        sz.resize(N + 1, 1);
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
 
        return true;
    }
};


struct sparse_table {
	vector<vector<int>> sparseTable;
	vector<int> lg;
	sparse_table(vector<int>& v) {
		int n = v.size();
		lg = vector<int>(n + 1);
		for (int i = 2; i <= n; i++) {
			lg[i] = lg[i - 1];
			if ((i & i - 1) == 0)lg[i]++;
		}
		int logN = lg[n];
		sparseTable = vector<vector<int > >(logN + 1);
		sparseTable[0] = v;
		for (int k = 1, len = 1; k <= logN; k++, len <<= 1) {
			sparseTable[k].resize(n);
			for (int i = 0; i + len < n; i++)
				sparseTable[k][i] = min(sparseTable[k - 1][i],
					sparseTable[k - 1][i + len]);
		}
	}
	int query(int l, int r) {
		int k = lg[r - l + 1];
		return min(sparseTable[k][l], sparseTable[k][r - (1 << k) + 1]);
	}
};


int perm[MAXN] , arr[MAXN] , nxt[MAXN] , par[LOG][MAXN];
int n , m , q;

void build(){
	for(int i =1 ;i <LOG; i++){
		for(int p =0 ; p < m ;p++){
			if(par[i - 1][p]!=-1)
				par[i][p] = par[i - 1][par[i - 1][p]];
		}
	}
}
 
int find_k_anc(int p , int k){
	
	int tm_p = p;
	for(int i =0 ;i < LOG ;i++){
		if((k&(1 << i))){
			tm_p = par[i][tm_p];
		}
		if(tm_p == -1)break;
	}
	return tm_p;
}


void solve(){

	cin >> n >> m >> q;
	for(int i =0 ;i < n; i++){
		cin >> perm[i];
	}	
	
	memset(par , -1 , sizeof par);
	for(int i =0 ;i < n; i++)nxt[perm[i]] = perm[(i + 1)%n];
	map<int , set<int> > mp;
	for(int i = 0 ;i <m ;i++){
		cin >> arr[i];
		mp[arr[i]].insert(i);
	}
	
	for(int i =0 ;i <m ;i++){
		auto it = mp[nxt[arr[i]]].lower_bound(i);
		if(it != mp[nxt[arr[i]]].end()) par[0][i] = *it;
	}
	
	
	build();
	
	vector<int> queries;
	
	for(int i =0 ;i < m ;i++){
		int val = find_k_anc(i , n -1);
		if(val == -1)val = INT_MAX;
		queries.push_back(val);
	}
	
	
	sparse_table spt(queries);	
	
	while(q--){
		int l , r;
		cin >> l >> r;
		l--;r--;
		int ans = spt.query(l , r);
		cout <<(ans <=r ? "1" :"0");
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