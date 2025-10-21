#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;


#define ll long long
#define sz(x) int(x.size())
const ll mod = 998244353;
const int INF = INT_MAX;
const int N = 1e5+5;
const double eps = -1e8;

//Tamplete

int dx[8] = {0, 1, 0, -1, 1, 1, -1, -1};
int dy[8] = {-1, 0, 1, 0, 1, -1, -1, 1};


void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

// good subarray 
// pbds
// gcc optmization program o3

struct edge{
	int id, l , r;
};


long long binpow(long long a, long long b) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2);
    if (b % 2)
        return res* res * a;
    else
        return res * res;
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
void Sieve(int n)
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
    // return primes;
}

// Factorization 

vector<ll> pfactors(ll n) {
    vector<ll> factors;
    for (ll x = 2; x*x <= n; x++) {
        while (n%x == 0) {
            factors.push_back(x);
            n /= x;
        } }
    if (n > 1) factors.push_back(n);
    return factors;
}

vector<ll> a , b;
int n; 
vector<ll> can(2*N);
bool good(int x){
	for(int i=0 ;i < n; i++)can[i]=0;
	b = a;
	ll need =0;
	if(b[n-1] < x)return false;
	for(int i =n-1 ;i>=2 ; i--){
		if(can[i] >=x)need = b[i];
		else need = b[i] - (x- can[i]);
		need/=3;
		can[i-1]+=need;
		can[i-2]+=2*need;
		// we dont need to modify can[i] with can[i]-=3*need;
		// cause b[i]-(x-can[i]) check that .
	}
	for(int i=0 ;i <n ;i++){
		if(can[i]+b[i]<x)return false;
	}
	return true;
}
void Process(){
	cin >> n;
	a.resize(n+10);
	for(int i=0 ;i < n ;i ++)cin >>a[i];
	ll l =1 ,r =1e9+1 , mid;
	for(int i=0 ;i < 36;i++){
		mid = (l+r)/2;
		if(good(mid))l = mid;
		else r =mid;
	}
	cout << l <<endl;
	
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // setIO("helpcross");
    int t ;cin >> t;
    while(t--)
    Process();    
    return 0;
}