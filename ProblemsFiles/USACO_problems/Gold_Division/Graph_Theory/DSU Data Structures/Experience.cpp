#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
struct DSU {
    int n;
    vector<int> p,sz,extra,points;
    DSU() {}
    DSU(int _n) : n(_n) {
        p.resize(n);
        sz.resize(n,1);
        points.resize(n);
        extra.resize(n);
        iota(p.begin(),p.end(), 0);
    }
    int get(int u) {
        return (u==p[u]? points[u]: (points[u]-extra[u]+get(p[u])));
    }
    int find(int u) {
        return (u== p[u] ? u : find(p[u]));
    }
    bool merge(int u, int v) {
        u=find(u),v=find(v);
        if(sz[u]<sz[v]) swap(u,v);
        if(u!=v) {
           p[v]=u;
           sz[u]+=sz[v];
           int x=points[u];
           extra[v]=x;
           return true;
        }
        return false;
    }
};
int main(int argc, char const *argv[]) {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(0);
    int n,q; cin>>n>>q;
    DSU dsu(n);
    while(q--) {
        string operation; cin>>operation;
        if(operation=="add") {
            int u,val; cin>>u>>val; --u;
            int pu=dsu.find(u);
            dsu.points[pu]+=val;
        }
        else if(operation=="join") {
            int u,v; cin>>u>>v;
            --u,--v;
            dsu.merge(u,v);
        }
        else {
            int u; cin>>u; --u;
            int ans=dsu.get(u);
            cout<<ans<<endl;
        }
    }
}