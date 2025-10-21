#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 2e5 + 5;
vector<int> tree[N];
int value[N]; // 0 or 1
int dp[N];    // Stores the opposite count for each node
int result[N]; // Final answer for each node

// Step 1: Compute dp[u] assuming node u as root
void dfs1(int u, int parent) {
    dp[u] = 0; // Start with zero opposite count
    for (int v : tree[u]) {
        if (v == parent) continue;
        dfs1(v, u);
        dp[u] += dp[v]; // Add opposite count from subtree
    }
    dp[u] += (value[u] == 0 ? 1 : 0); // Add self if needed
}

// Step 2: Reroot to compute for all nodes
void dfs2(int u, int parent) {
    result[u] = dp[u]; // Store the result for this node

    for (int v : tree[u]) {
        if (v == parent) continue;

        // Remove v's contribution from u
        dp[u] -= dp[v];
        dp[u] -= (value[v] == 0 ? 1 : 0);

        // Move root to v
        dp[v] += dp[u];
        dp[v] += (value[u] == 0 ? 1 : 0);

        dfs2(v, u);

        // Restore original values (rollback changes)
        dp[v] -= (value[u] == 0 ? 1 : 0);
        dp[v] -= dp[u];
        dp[u] += (value[v] == 0 ? 1 : 0);
        dp[u] += dp[v];
    }
}

int child[N];

void dfs3(int v , int p = -1 , int f = 0){
	value[v] = f;
	child[v]+=(p!=-1);
	for(auto u : tree[v]){
		if(u == p)continue;
		dfs3(u , v , f^1);
		child[v]++;
	}
}


struct DSU {
    vector<int> p, sz;
    int component = 0;
 
    DSU(int N) {
        p.resize(N + 1);
        iota(p.begin(), p.end(), 0);
        sz.resize(N + 1, 1);
        component = N;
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
        component--; 
        return true;
    }
};

int main() {
    int n , m;
    cin >> n >> m;
	vector<pair<int , int > > ed;
    for(int i =0 ;i <m ;i++){
    	int u ,v;
    	cin >> u >> v;
    	u--;v--;
    	ed.push_back({u , v});
    }
    
    DSU dsu(n);
    
    ll cnt = 0;
    int idx = 0;
    for(auto [v , u] : ed){
    	if(dsu.unite(u , v)){
    		tree[u].push_back(v);
    		tree[v].push_back(u);
    		idx = v;
    	}
    	else cnt++;
    }
    
    for(int i =0 ;i<n ;i++)if(dsu.unite(idx , i)){
    	tree[i].push_back(idx);
    	tree[idx].push_back(i);
    }

	dfs3(0);
    dfs1(0, -1); // Root at node 0
    dfs2(0, -1); // Rerooting

	ll ans = 0;
    for (int i = 0; i < n; i++) {
        ans+=(result[i]-child[i])/2;
    }
    ans-=cnt;
    cout <<(ans&1 ? "Aoki\n" :"Takahashi\n");
    cout << endl;

    return 0;
}
