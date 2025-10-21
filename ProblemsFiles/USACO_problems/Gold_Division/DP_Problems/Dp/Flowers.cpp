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


int q , k;
ll f[N] , s[N];

void solve(){
	int tt, k;
  scanf("%d %d", &tt, &k);
  f[0] = 1;
  for (int i = 1; i < N; i++) {
    f[i] = f[i - 1];
    if (i >= k) {
      f[i] += f[i - k];
      if (f[i] >= mod) {
        f[i] -= mod;
      }
    }
  }
  s[0] = 0;
  for (int i = 1; i < N; i++) {
    s[i] = s[i - 1] + f[i];
    if (s[i] >= mod) {
      s[i] -= mod;
    }
  }
  while (tt--) {
    int a, b;
    scanf("%d %d", &a, &b);
    printf("%lld\n", (s[b] - s[a - 1] + mod) % mod);
  }
	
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