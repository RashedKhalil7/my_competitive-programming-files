#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;


#define ll long long
#define sz(x) int(x.size())
const ll mod = 1000000007;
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
	string q;
	int v,u;
	// bool operator<(const Edge& y) { return < y.w; }
};


long long binpow(long long a, long long b) {
    if (b == 0)
        return 1;
    long long res = binpow(a%mod, b / 2);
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

ll dp[100001][101];
void Process(){
	int n, m; cin >> n >> m;
	vector<int> a(n);
	for(int i =0 ;i < n ;i++)cin >> a[i];
	if(a[0]==0)fill(dp[0] , dp[0]+101 , 1);
	else dp[0][a[0]] =1;
	
	for(int i = 1 ;i < n;i ++){
		if(a[i]==0){
			for(int j =1 ;j <=m ;j ++){
				for(int k :{j-1, j , j+1}){
					if(k>=1 && k <=m){
						dp[i][j] +=	dp[i-1][k];
						dp[i][j]%=mod;
					}
				}
			}
		}
		else{
			dp[i][a[i]] += dp[i-1][a[i]];
			if(a[i]-1>0)dp[i][a[i]] +=dp[i-1][a[i]-1];
			if(a[i]+1 <=m)dp[i][a[i]]+=dp[i-1][a[i]+1];
			dp[i][a[i]]%=mod;
		}
	}
	
	ll ans =0;
	for(int i =1 ;i<=m ;i++){
		ans += dp[n-1][i];
		ans%=mod;
	}
	
	cout << ans ;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // setIO("cardgame");
    // int t ;cin >> t;
    // while(t--)
    Process();    
    return 0;
}