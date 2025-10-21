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


long long binpow(long long a, long long b , ll mod) {
    if (b == 0)
        return 1;
    long long res = binpow(a%mod, b / 2 , mod);
    if (b % 2)
        return res%mod * res%mod * a%mod;
    else
        return res%mod * res%mod;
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
 	int find(int x){
 		x = get(x);
 		return maxm[x] ;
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

ll n;
vector<int> pos , a;

void solve(){
	cin >> n;
	for(int i=0;i<n;i++){
		
		int x ; cin >> x;
		if(x==1)pos.push_back(i);
		a.push_back(x);
	}
	int k = sz(pos);
	vector<vector<ll> > dp(n+1 , vector<ll>(k+1, INF));
	dp[0][0] =0 ;
	for(int i=0 ; i< n;i++){
		for(int j= 0 ; j<=k ; j++){
			
			// if(dp[i][j]== INF)continue;
			dp[i+1][j] = min(dp[i+1][j] , dp[i][j]);
			if(j < k && a[i]==0){
				dp[i+1][j+1] = min(dp[i+1][j+1] , dp[i][j] + abs(pos[j] - i));
			}
		}
	}
	cout << dp[n][k] ;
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