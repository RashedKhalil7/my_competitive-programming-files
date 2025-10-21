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

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

const int MAXN = 300005, INF = 1e9 , MOD = 998244353;//998244353 1e9 + 7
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



int ffact[MAXN];
void fastf(){
	for(int i=2 ;i <MAXN;i++){
		if(ffact[i]==0)
			for(int j = i ;j<MAXN;j+=i){
				ffact[j] = i;
			}
	}
}


struct trie_node {
	trie_node *nxt[2];
	int cnt;
	trie_node() {
		memset(nxt, 0, sizeof(nxt));
		cnt = 0;
	}
} root;
 
void update(int x, char ch) {
	trie_node *cur = &root;
	for (int i = 31; i >= 0; i--) {
		bool b = (x & 1 << i);
		cur->cnt += (ch == '+' ? 1 : -1);
		if (cur->nxt[b] == NULL)
			cur->nxt[b] = new trie_node();
		cur = cur->nxt[b];
	}
	cur->cnt += (ch == '+' ? 1 : -1);
}

int query(int x){
	trie_node *cur = &root;
	int ans = 0;
	for(int i = 31 ; i >=0 ;i--){
		bool need = !!(x & 1<<i) ^ 1;
		if(cur->nxt[need]!=NULL && cur->nxt[need]->cnt>0){
			ans|=(1<<i);
			cur=cur->nxt[need];
		}
		else{
			cur = cur->nxt[!need];
		}
	}
	return ans;
}


int L[MAXN] , R[MAXN];
int n;
bool good(int m){
	int Rpos = 0 , Lpos = 0;
	for(int i =0 ;i <n ;i++){
		Lpos = max(L[i] , Lpos - m);
		Rpos = min(Rpos + m , R[i]);
		if(Lpos > Rpos){
			return false;
		}
	}
	return true;
}


int tc = 0;

void solve(){
	int n ;cin >> n;
	int a[n];
	for(int i =0 ;i < n;i++)cin >> a[i];
	
	vector<int> adj[n];
	for(int i = 0 ;i < n - 1;i++){
		adj[i].push_back(i + 1);
		adj[i + 1].push_back(i);
		
	}
	
	
	auto good=[&](int m){
		queue<int > q;
		bool vis[n];
		memset(vis , 0 , sizeof vis);
		for(int i =0 ;i <n ;i++){
			if(a[i] <=m){
				vis[i] = 1;
				q.push(i);
			}
		}
		
		while(q.empty()==false){
			int u = q.front();
			q.pop();
			for(auto v : adj[u]){
				if(vis[v] == 0 && abs(a[u] - a[v]) <=m){
					vis[v] = 1;
					q.push(v);
				}
			}
		}
		
		int sum =0;
		for(int i =0 ;i <n ;i++)sum+=vis[i];
		return sum == n;
		
	};
	
	int l = 0 , r = 2e9;
	while(l < r){
		int m = (l + r)/2;
		if(good(m))r = m;
		else l = m + 1;
	}
	
	cout << "Case #" << tc <<": "<<r<<"\n";
	
	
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
    // setIO("pairup");
    // init();
    // fastf();
	int multitest = 1;
	cin >> multitest;
	while(multitest--){
		tc++;
		solve();
	}
	return 0;
}