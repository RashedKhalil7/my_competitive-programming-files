#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
#define ll long long 
typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;


#define ll long long
#define sz(x) int(x.size())
#define mod 1000000007
const int INF = 1e9;
const int N = 1e5+5;

//Tamplete

int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1};
int dy[8] = {0, -1, 0, 1, 1, -1, -1, 1};

void setIO(string s){

    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

ll a, b;
set<ll> ans;
map<ll  , ll> par;
bool bfs(){
	queue<ll > q;
	q.push(a);
	map<ll , bool > vis;
	vis[a] = 1;
	par[a] = -1;
	while(sz(q)){
		int s = sz(q);
		while(s--){
			ll tar = q.front();
			q.pop();
			if(tar==b){
				// par[b] =tar;
				// cout << tar<<" " <<b<<endl;;
				while(par[tar]!=-1){
					ans.insert(tar);
					tar= par[tar];
				}
				ans.insert(a);
				return true;
			}
			if(tar*2<=b && !vis[tar*2]){
				q.push(tar*2);
				vis[tar*2]=1;
				par[tar*2] = tar;
			}
			ll d = tar*10+1;
			if(d<=b && !vis[d]){
				q.push(d);
				vis[d] =1;
				par[d] = tar;
			}
		}
	}
	return false;
}

void solve(){
	cin >> a >>b;
	bool ok =bfs();
	if(ok){
		cout <<"YES\n";
		cout << ans.size()<<endl;
		for(auto x : ans)cout << x <<" ";
		return;
	}
	cout <<"NO\n";
	
	
}


int main(){
	ios_base::sync_with_stdio(false);
	// setIO("closing");
	// int t; cin >>t;
	// while(t--)
		solve();
	return 0;
}