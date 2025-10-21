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


int n ;
pair<int , int > v[1001];
vector<int> adj[1001];
bool used[1001];
int dfs(int u){
	used[u] =1;
	int cow =1;
	for(auto u1 : adj[u]){
		if(used[u1])continue;
		cow+=dfs(u1);
	}
	return cow;
}

ll distance(pair<int , int > & a ,pair<int , int > &b){
	return 1LL*ceil((a.first - b.first)*(a.first - b.first) + (a.second - b.second)*(a.second - b.second));
}
bool binary_search(ll dist){
	for(int i =0 ;i <=1000 ;i++)adj[i].clear();
	memset(used , 0 , sizeof used);
	for(int i =0 ;i < n ;i++){
		for(int j =i+1 ;j< n;j++){
			if(distance(v[i] , v[j]) <=dist){
				adj[i].push_back(j);
				adj[j].push_back(i);
			}
		}
	}
	return (dfs(0)==n);
	
}
void solve(){
	cin >> n;
	for(int i =0 ;i < n;i++){
		cin >> v[i].first >> v[i].second;
	}
	ll l =0 , r = 1e18 , mid  ,ans =r;
	while(l<=r){
		mid =l+(r-l)/2;
		if(binary_search(mid)){
			r = mid-1;
			ans = min(mid , ans);
		}
		else l = mid+1;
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