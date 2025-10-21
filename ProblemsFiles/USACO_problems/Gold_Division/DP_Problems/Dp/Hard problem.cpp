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
	string q;
	int v,u;
	// bool operator<(const Edge& y) { return < y.w; }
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

ll dp[N][2];
ll c[N];
void Process(){
	int n; cin >> n;
	for(int i =0 ;i < n ;i++)cin>>c[i];
	string s , st; cin >> s;
	st =s;
	reverse(st.begin() , st.end());
	dp[0][0] = 0ll;
	dp[0][1] = c[0];
	for(int i =1 ;i <=n ; i++)for(int j =0 ;j<2 ;j++)dp[i][j] =1e18;
	for(int i =1 ;i < n ;i++){
		string ss ,stt ; cin >> ss;
		stt = ss;
		reverse(stt.begin() , stt.end());
		if(s <= ss){
			dp[i][0] = min(dp[i][0] , dp[i-1][0]);
		}
		if(s <= stt){
			dp[i][1] =min(dp[i][1] , dp[i-1][0]+c[i]);
		}
		if(st <= ss){
			dp[i][0] = min(dp[i][0] , dp[i-1][1]);
		}
		if(st <=stt){
			dp[i][1] = min(dp[i][1] , dp[i-1][1]+c[i]);
		}
		s = ss;
		st = stt;
	}
	ll ans = min(dp[n-1][0] , dp[n-1][1]);
	cout << (ans ==1e18?-1:ans)<<endl;
	
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // setIO("helpcross");
    // int t ;cin >> t;
    // while(t--)
    Process();    
    return 0;
}