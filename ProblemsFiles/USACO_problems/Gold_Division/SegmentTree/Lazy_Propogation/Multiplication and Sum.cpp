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

ll t[4 * MAXN] , lazy[4 * MAXN];
ll a[MAXN];
ll combine(ll a,  ll b){
	return (a%MOD + b%MOD)%MOD;
}

void build(ll a[], int v, int tl, int tr) {
    if (tl == tr) {
        t[v] = 1;
        lazy[v] = 1;
    } else {
        int tm = (tl + tr) / 2;
        build(a, v*2+1, tl, tm);
        build(a, v*2+2, tm+1, tr);
        t[v] = combine(t[v*2+1], t[v*2 + 2]);
    }
}

void push(int v) {
    t[v*2+1] *= lazy[v];
    t[v*2+1]%=MOD;
    lazy[v*2+1] *= lazy[v];
    lazy[v*2+1]%=MOD;
    t[v*2+2] *= lazy[v];
    t[v*2+2]%=MOD;
    lazy[v*2+2] *= lazy[v];
    lazy[v*2+2]%=MOD;
    lazy[v] = 1;
}

void update(int v, int tl, int tr, int l, int r, ll addend) {
    if (l > r) 
        return;
    if (l == tl && tr == r) {
        t[v] *= addend;
        t[v]%=MOD;
        lazy[v] *= addend;
        lazy[v]%=MOD;
    } else {
        push(v);
        int tm = (tl + tr) / 2;
        update(v*2+1, tl, tm, l, min(r, tm), addend);
        update(v*2+2, tm+1, tr, max(l, tm+1), r, addend);
        t[v] = combine(t[v*2+1], t[v*2+2]);
    }
}

ll query(int v, int tl, int tr, int l, int r) {
    if (l > r)
        return 0;
    if (l == tl && tr == r)
        return t[v];
    push(v);
    int tm = (tl + tr) / 2;
    return combine(query(v*2+1, tl, tm, l, min(r, tm)), 
               query(v*2+2, tm+1, tr, max(l, tm+1), r));
}


void solve(){
	int n , q;
	cin >>n >> q;
	
	build(a,0 , 0 , n -1);
	while(q--){
		int t , l ,r;
		cin >> t >> l >> r;
		if(t == 2){
			cout <<query(0 , 0 , n-1  , l , r-1) <<"\n";
		}
		else{
			ll v;
			cin >> v;
			update(0 , 0 , n-1 , l , r-1 , v);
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
    // setIO("cowland");
    // init();
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}