#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;


#define ll long long
#define sz(x) int(x.size())
#define mod 1000000007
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
struct DSU {
    vector<ll> p, sz;
 
    DSU(int N) {
        p.resize(N + 1);
        iota(p.begin(), p.end(), 0);
        sz.resize(N + 1, 1);
    }
 
    int get(int u) {
        return u == p[u] ? u : p[u] = get(p[u]);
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
 
        return true;
    }
};


void solve(){
	int n, e ,k ;cin >> n >> e>>k;
	vector<edge> arr;
	for(int i=0;i<e;i++){
		int x,y; cin >> x >>y;
	}
	DSU dsu(n+1);
	for(int i=0;i<k;i++){
		string q;
		int v, u ;
		cin >> q >> v >>u;
		arr.push_back({q,v,u});
	}
	reverse(arr.begin() , arr.end());
	vector<string > ans;
	for(auto x: arr){
		if(x.q=="cut"){
			dsu.unite(x.v ,x.u);
		}
		else{
			if(dsu.get(x.v)==dsu.get(x.u))
				ans.push_back("YES");
			else ans.push_back("NO");
			
		}
	}
	reverse(ans.begin() , ans.end());
	for(auto x: ans)cout << x<<endl;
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