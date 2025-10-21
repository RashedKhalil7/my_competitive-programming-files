#include <bits/stdc++.h>
// #pragma GCC optimize("Ofast")
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;


#define f first
#define s second
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define ll long long
#define sz(x) int(x.size())
#define cbit(x) __builtin_popcountll(x);
const int mod = 1e9+7;
// const int MOD =  998244353;
const ll MOD = 1e9+7;
const int INF = INT_MAX;
const int T = 1e5+5;
const double eps = 10e-7;
int N = 1e6+5;

//Tamplete

int dx[8] = {0, 0, 1, -1, -1, 1, -1, 1};
int dy[8] = {-1, 1, 0, 0, 1, -1, -1, 1};

bool AreSame(double a, double b) {
    return std::fabs(a - b) < std::numeric_limits<double>::epsilon();
}

int Bit(int mask, int b) { return (mask >> b) & 1; }

void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}


// struct Edge {
// 
	// ll f,s,t;
// 
// };
// 
// bool operator<(const Edge& x, const Edge& y) { 
	// if(x.f==y.f)return x.rem < y.rem;
	// else return x.f < y.f;
// }


long long binpow(long long a, long long b) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2);
    if (b % 2)
        return res* res * a;
    else
        return res* res;
}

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


multiset<ll> LIS(vector<ll> A)
{
	ll a = A.size();
	multiset<ll> S;
	multiset<ll>::iterator it;
	for(int i =0 ;i <a ;i++)
	{
		S.insert(A[i]);
		it = S.upper_bound(A[i]);
		if (it != S.end()) S.erase(it);
	}
	return S;
}
 
multiset<ll> LSIS(vector<ll> A) // a.k.a Longest Strictly Increasing Sequence
{
	ll a = A.size();
	multiset<ll> S;
	multiset<ll>::iterator it;
	for(int i =0 ;i <a ;i++)
	{
		S.insert(A[i]);
		it = S.lower_bound(A[i]);
		it++;
		if (it != S.end()) S.erase(it);
	}
	return S;
}



template<class T, int size>
struct fenwick {
	T a[size];
 
	/* precondition: pos > 0 */
	void add(int pos, const T& val) {
		while (pos < size) {
			a[pos] += val;
			pos += pos & -pos;
		}
	}
 
	T sum(int pos) {
		T ret = T();
		while (pos > 0) {
			ret += a[pos];
			pos -= pos & -pos;
		}
		return ret;
	}
};



vector<ll> prime;
vector<bool> Sieve(int n)
{
    vector<bool> primes(n + 1, true);
    primes[0] = 0;
    primes[1] = 0;
    for (int i = 2; i * i <= n; i++)
    {
        if (primes[i])
        {
        	// prime.push_back(i);
            for (int j = i * i; j <= n; j += i)
            {
                primes[j] = false;
            }
        }
    }
    return primes;
}

// fast Factorization .
int MaxDiv[1000005];
void FastFactor(){
	for(int i = 2 ;i < 1000001 ;i++){
    	if(MaxDiv[i]==0){
    		for(int j =i ;j <1000001; j+=i)MaxDiv[j] = i;
    	}
    }
}


// Factorization 

vector<ll> pfactors(ll n) {
    vector<ll> factors;
    for (ll x = 2; x*x <= n; x++){
        while (n%x == 0) {
            factors.push_back(x);
            n /= x;
        } }
    if (n > 1) factors.push_back(n);
    return factors;
}


int mul(int a, int b) {
    return (1LL * a * b) % MOD;
}
 
int add(int a, int b) {
    int s = (a+b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int sub(int a, int b) {
    int s = (a+MOD-b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int po(int a, ll deg)
{
    if (deg==0) return 1;
    if (deg%2==1) return mul(a, po(a, deg-1));
    int t = po(a, deg/2);
    return mul(t, t);
}
 
int inv(int n)
{
    return po(n, MOD-2);
}
 

const int LIM = 1e6 + 5;
 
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

// return the number of ways we can rearrange the permutation the no number 
// return to it's original position.
vector<ll> Derangement(int n){
	vector<ll> D(n+2);
	D[1] =0;
	D[2] =1;
	for(int i =3 ; i<=n;i++){
		D[i] = ((D[i-2]%MOD+D[i-1]%MOD)%MOD * ((i-1)%MOD))%MOD;
	}
	return D;
}

// note :- 
// Yet Another Walking Robot 
// m choose n (m-1 choose n-1)
// lcm(1 to 22) > 1e9.
// 1500 consecutive integers always contain at least one prime
// |x1-x2| + |y1-y2| think in 1D
// unimodal and non-unimodal perumtation
// good subarray 
// pbds
// gcc optmization program o3
// gcd(a,b)=g, then a/g and b/g should be coprime xxxxxx.
//if a1 and a2 are coprime gcd(a1*a2,b)=gcd(a1,b)*gcd(a2,b)xx.
// all stl have cmp.

struct cmp{
	bool operator()(const pair<int , int > &a , const pair<int ,int > &b){
		int lena = a.second-a.first+1;
		int lenb = b.second-b.first+1;
		if(lena == lenb)
			return a.first < b.first;
		return lena > lenb;
	}
};


//https://github.com/Ashishgup1/Competitive-Coding
//fenwickTree data structures
fenwick<int, 1000005> FenwickTree;

void solve()
{
	
}   
int main() {
   	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    // setIO("helpcross");
    // freopen("closing.in" , "r" , stdin);
    // cout << fixed <<setprecision(6) ;
    // init();
    int t =1 ; 
    // cin >> t;
    while(t--)
    solve();    
    return 0;
}