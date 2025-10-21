#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const double eps = 10e-7;
const int MOD = 1000000007;
const int mod = 998244353;
const int inf = 1e9;
const ll INF = 2e18;
const int N = 100005;
 
int cbit(int x){
	return __builtin_popcount(x);
}
long long binpow(long long a, long long b , long long MOD) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2 , MOD);
    if (b % 2)
        return res%MOD* res%MOD * a%MOD;
    else
        return res%MOD* res%MOD;
}
 
 
// special cases && implementation
// https://codeforces.com/contest/448 T.T.C
// https://codeforces.com/contest/977/problem/F
// https://discuss.codechef.com/t/segment-tree-problems-of-codeforces-edu-with-code-and-some-explanation/82461/5
// https://docs.google.com/document/d/1E8j0FCoNbdptnaPxwmeaRqp6UkTGPg-6NUjLGJDNGMI/edit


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

struct edge{
	int a, b , dist;
};
int n ;
void solve(){
	cin >> n;
	pair<int , int >v[n];
	for(int i =0 ;i < n;i++){
		cin >> v[i].first >> v[i].second;
	}
	DSU dsu(n+1);
	vector<edge> Edge;
	for(int i =0 ;i < n;i++){
		for(int j = i+1 ;j < n; j++){
			int dx = v[i].first - v[j].first;
			int dy = v[i].second - v[j].second;
			Edge.push_back({i , j , dx*dx + dy*dy});
		}
	}
	sort(Edge.begin() , Edge.end() , [&](edge &a , edge &b ){return a.dist <b.dist;});
	
	int cn = n , idx =0 , ans =1000000000;
	for(auto e : Edge){
		if(dsu.unite(e.a , e.b)){
			ans = e.dist;
			if(--cn == 1)break;
		}
	}
	cout << ans <<"\n";
}
 
 
void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}
 
 
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
   setIO("moocast");
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}