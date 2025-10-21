#include<bits/stdc++.h>

using namespace std;
const int MAXN = 2e5+5;

vector<pair<int ,int > > adj[MAXN];
vector<int> color(MAXN);
int cnt[2];
bool impossible = false;
void dfs(int v){
	cnt[color[v]]++;
	for(auto [u , t] : adj[v]){
		if(color[u] == -1){
			color[u] = t ^ color[v];
			dfs(u);
		}
		else if(color[u]!=(t ^ color[v])){
			impossible = true;
		}
	}
}
void solve(){	
	int n , m;
	cin >> n >> m;
	for(int i =0 ;i <n ;i++){
		adj[i].clear();
		color[i] = -1;
		impossible = false;
	}
	for(int i =0 ;i < m ;i++){
		int x, y;
		string s;
		cin >> x >> y >> s;
		x--;y--;
		if(s == "imposter"){
			adj[x].push_back({y , 1});
			adj[y].push_back({x , 1});
		}
		else{
			adj[x].push_back({y , 0});
			adj[y].push_back({x , 0});
		}
	}
	int ans = 0;
	for(int i =0 ;i <n ;i++){
		if(color[i]!=-1)continue;
		color[i] = 0;
		cnt[0] = cnt[1] = 0;
		dfs(i);
		ans+=max(cnt[0] , cnt[1]);
	}
	
	if(impossible){
		cout <<"-1\n";
		return;
	}
	
	cout << ans <<"\n";
}

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int tc = 1;
	cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}