#include <bits/stdc++.h>
// #pragma GCC optimize("Ofast")
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef tree<pair<int, int > ,null_type,less< pair<int , int > >,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;


#define ll long long
#define sz(x) int(x.size())
#define cbit(x) __builtin_popcountll(x);
const int mod = 1e9+7;
// const int MOD =  998244353;
const ll MOD = 1e9+7;
const int INF = INT_MAX;
const int T = 1e5+5;
const double eps = -1e8;

//Tamplete

int dx[8] = {0, 0, 1, -1, -1, 1, -1, 1};
int dy[8] = {-1, 1, 0, 0, 1, -1, -1, 1};

bool AreSame(double a, double b) {
    return std::fabs(a - b) < std::numeric_limits<double>::epsilon();
}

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

// Factorization 

// note :- 
// Yet Another Walking Robot 
// m choose n (m-1 choose n-1)
// lcm(1 to 22) > 1e9.
// |x1-x2| + |y1-y2| think in 1D
// unimodal and non-unimodal perumtation
// good subarray 
// pbds
// gcc optmization program o3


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

void solve(){
	
	// https://codeforces.com/contest/13/problem/C?f0a28=1
	int n ; cin >> n;
	priority_queue<ll> pq;
	ll c , k =0;
	for(int i =0 ;i < n;i++){
		cin >> c;
		pq.push(c);
		if(pq.top()>c){
			k+=pq.top()-c;
			pq.pop();
			pq.push(c);
		}
	}
	cout << k ;
}

int main() {
   	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    // setIO("helpcross");
    // freopen("closing.in" , "r" , stdin);
    // cout << fixed <<setprecision(6) ;
    // init();
    int t ; cin >> t;
    while(t--)
    solve();    
    return 0;
}