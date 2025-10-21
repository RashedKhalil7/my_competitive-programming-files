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

int n1 ,n2 ,k1 ,k2 ;
ll dp[101][101][11][11];

ll sol(int i1 ,int i2 ,int x1, int x2){
	if(i1+i2 ==0)return 1;
	ll &ret = dp[i1][i2][x1][x2];
	if(ret!=-1)return ret;
	ll s1 =0 , s2 =0 ;
	if(x1 && i1)s1 = sol(i1-1 , i2, x1-1, k2) %(ll)1e8;
	if(x2 && i2)s2 = sol(i1 , i2-1 ,k1 ,x2-1) %(ll)1e8;
	return ret =(s1+s2)%(ll)1e8;
}

void solve(){
	cin >> n1 >>n2 >>k1>> k2;

	memset(dp,-1,sizeof dp);
	cout << sol(n1, n2 ,k1 ,k2) ;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // int t;cin>>t;
    // while(t--)
    	solve();
    return 0;
}