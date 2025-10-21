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

const int MAXN = 100005 , INF = 1e9 , MOD = 1e9 + 7;//998244353 1e9 + 7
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




int a[4*MAXN] ;
ll trees[4*MAXN];

ll sum(ll a,  ll b){
	return a + b;
}
void build(int p , int l , int r){
	if(l == r){
		trees[p] = a[l];
		return;
	}
	int mid = (l+r)/2;
	build(2*p + 1 , l , mid);
	build(2*p+2 , mid+1 ,r);
	trees[p] = sum(trees[2*p + 2] , trees[2*p+1]);
}

void update(int p , int pos , ll val , int l , int r){
	if( l ==r){
		trees[p] += val;
		return;
	}
	int mid = (l+r)/2;
	if(pos<=mid){
		update(2*p + 1 , pos , val ,l , mid );
	}
	else{
		update(2*p+2 , pos , val , mid+1 ,r);
	}
	trees[p] = sum(trees[2*p+1] , trees[2*p + 2]);
}

ll query(int p , int l , int r , int lq , int rq){
	if(l > rq || r < lq)return 0;
	if(lq <=l && r <=rq)return trees[p];
	int mid = (l+r)/2;
	
	return (query(2*p+2 , mid+1 ,r , lq , rq) + query(2*p + 1, l, mid , lq , rq));
}

template <class T> struct Seg {

	int n;

	T ID = 0;

	vector<T> seg;

	T comb(T a, T b) { return a + b; }

	void init(int _n) {

		n = _n;

		seg.assign(n * 2, ID);

	}

	void pull(int p) { seg[p] = comb(seg[p * 2], seg[p * 2 + 1]); }

	void upd(int i, T val) {

		seg[i += n] += val;

		for (i /= 2; i; i /= 2) { pull(i); }

	}

	T query(int l, int r) {

		T ra = ID, rb = ID;

		for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {

			if (l & 1) ra = comb(ra, seg[l++]);

			if (r & 1) rb = comb(rb, seg[--r]);

		}

		return comb(ra, rb);

	}

};

void solve(){
	int n , q;
	cin >> n >> q;
	vector<int> a(n + 1);
	Seg<ll> segtree;
	segtree.init(n + 1);
	
	for(int i =1 ;i<=n ;i++){
		cin >> a[i];
		segtree.upd(i , a[i] - a[i - 1]);
	}
	while(q--){
		int type;cin >> type;
		if(type == 1){
			int l ,r , val;
			cin >> l >> r >> val;
			segtree.upd(l , val);
			segtree.upd(r + 1 , -val);
		}
		else{
			int p;cin >> p;
			cout << segtree.query(1 , p)<<"\n";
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
    // setIO("Walk");
    // init();
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}