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
 
const int MAXN = 300005 , INF = 1e9 , MOD = 998244353;//998244353 1e9 + 7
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
int mul(ll a, ll b) {
    return (1LL * a%MOD * b%MOD) % MOD;
}
 
int add(ll a, ll b) {
    ll s = (a+b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
ll sub(ll a, ll b) {
    ll s = (a+MOD-b);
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


class SGT
{
public:
    int n;
    const int INF = 0;
    vector<int > t;
    SGT(int _n)
    {
        n = _n;
        t.resize(4 * n);
    }
 
    int combine(int a ,int b)
    {
        return max(a  ,b);
    }
 
    void update(int v, int tl, int tr, int pos, int new_val)
    {
        if (tl == tr)
        {
            t[v] = new_val;
        }
        else
        {
            int tm = (tl + tr) / 2;
            if (pos <= tm)
                update(v * 2, tl, tm, pos, new_val);
            else
                update(v * 2 + 1, tm + 1, tr, pos, new_val);
            t[v] = combine(t[v * 2], t[v * 2 + 1]);
        }
    }
    int query(int l, int r)
    {
        return query(1, 0, n - 1, l, r);
    }
    void update(int pos, int new_val)
    {
        update(1, 0, n - 1, pos, new_val);
    }
    int query(int v, int tl, int tr, int l, int r)
    {
        if (l > r)
            return INF;
        if (l == tl && r == tr)
        {
            return t[v];
        }
        int tm = (tl + tr) / 2;
        return combine(query(v * 2, tl, tm, l, min(r, tm)), query(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
    }
};

void solve(){	
	int n , q;
	cin >> n >> q;
	int a[n];
	for(int i =0 ;i < n;i++){
		cin >> a[i];
	}
	
	vector<int > CCA = {0};
	for(int i =0 ;i < n;i++)CCA.push_back(a[i]);	
	getunique(CCA);
	int m = sz(CCA);
	map<int , int > MAP;
	for(int i =0 ;i < m ;i++)MAP[CCA[i]] = i;
	
	SGT dp(m + n + 1) , pref_max(m + n + 1);
	vector<int> array(n + 1);
	for(int i =0 ;i < n;i++){
		int x = MAP[a[i]];
		
		int max_val = dp.query(0 , x - 1) + 1;
		dp.update(x , max_val);
		array[i] = dp.query(0 , x);
	}
	
	vector<int> ord(q);
	vector<pair<int , int > > ar;
	for(int i =0 ;i< q ;i++){
		int x , y;
		cin >> x >>y;
		ar.push_back({x , y});
	}
	
	iota(ord.begin() , ord.end() , 0);
	sort(ord.begin() , ord.end() , [&](int x , int y){
		if(ar[x].first == ar[y].first)return ar[x].second < ar[y].second;
		return ar[x].first < ar[y].first;
	});
	
	int start = 1;
	vector<int> ans(q);
	for(int i =0 ;i < q ;i++)
	{
		auto [x , y] = ar[ord[i]];
		while(start <= x){
			pref_max.update(MAP[a[start-1]] ,array[start-1]);
			start++;
		}
		int idx = upper_bound(CCA.begin() , CCA.end() , y) - CCA.begin();
		ans[ord[i]] = pref_max.query(0 , MAP[CCA[idx - 1]]);
	}
	for(auto it : ans)cout <<it <<"\n";
	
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
    // cout << setprecision(10);
    // setIO("Walk");
    // init();
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}