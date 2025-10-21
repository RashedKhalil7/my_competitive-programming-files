#include <bits/stdc++.h>

using namespace std;

#define ll long long 
#define NumofDigits(n) ((int)log10(n)+1)
#define rep(i, a, b) for (int i = a; i < b; ++i)


const int N = 5e5+5;

//UnionFind Data Structure 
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
	
}

int main(){
	ios_base::sync_with_stdio(false);
	solve();
	return 0;
}