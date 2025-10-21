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

int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1};
int dy[8] = {0, -1, 0, 1, 1, -1, -1, 1};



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
vector<bool> SieveofEratosthenes(int n)
{
    vector<bool> primes(n + 1, true);
    primes[0] = 0;
    primes[1] = 0;
    for (int i = 2; i * i <= n; i++)
    {
        if (primes[i])
        {
            for (int j = i * i; j <= n; j += i)
            {
                primes[j] = false;
            }
        }
    }
 
    return primes;
}


int n ,q , t=0;
vector<int> a(201);
ll dp[205][205][22];
int d ,m;
ll calc(int idx ,int x, ll sum){
	if(x==m && sum%d==0)return 1;
	if(x==m && sum%d!=0)return 0;
	if(idx==n)return 0;
	ll &ret = dp[idx][x][sum];
	if(ret!=-1)return ret;
	return ret = calc(idx+1,x+1,(sum+a[idx])%d) + calc(idx+1, x ,sum%d);
}
void solve(){
	while(true){
		scanf("%d%d" , &n,&q);
		if(n+q==0)break;
		t++;
		printf("SET %d:\n" ,t);
		a.clear();
		for(int i =0 ;i  <n ;i++){
			scanf("%d" ,&a[i]);
		}
		int tc =1;
		while(q--){
			scanf("%d%d" , &d, &m);
			memset(dp,-1,sizeof dp);
			ll ans = calc(0 , 0 ,0ll);
			printf("QUERY %d: %lld\n" , tc ,ans);
			tc++;
		}
	}
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // int t;
    // scanf("%d" , &t)
    // for(int i =1 ;i <=t ;i++)
    	solve();
    return 0;
}