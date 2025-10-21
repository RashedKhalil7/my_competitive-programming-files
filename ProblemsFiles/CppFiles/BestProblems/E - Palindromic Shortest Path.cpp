#include<bits/stdc++.h>
 
using namespace std;
 
 
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 
using namespace __gnu_pbds; 
  
#define ordered_set tree<int, null_type,less<int>, rb_tree_tag,tree_order_statistics_node_update> 
  
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)
 
 
#define ll long long
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
typedef priority_queue<int> pq_max;
typedef priority_queue<int, vector<int>, greater<int>> pq_min;
 
const int MAXN = 200005 , INF = 1e9 , MOD = 998244353;//998244353 1e9 + 7
const ll inf = 1e18;
int dx[] = {1 , -1 , 0 , 0 ,1 , -1 , 1 , -1};
int dy[] = {0 , 0 , 1 , -1 ,1 , -1 , -1 , 1};
 
// fast power
long long binpow(long long a, long long b , long long MOD) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2 , MOD);
    if (b % 2)
        return res%MOD* res%MOD * a%MOD;
    else
        return res%MOD* res%MOD;
}
int mul(ll a, ll b) {
    return (1LL * a * b) % MOD;
}
 
int add(ll a, ll b) {
    ll s = (a+b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int sub(ll a, ll b) {
    int s = (a+MOD-b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int po(ll a, ll deg)
{
    if (deg==0) return 1;
    if (deg%2==1) return mul(a, po(a, deg-1));
    int t = po(a, deg/2);
    return mul(t, t);
}
 
int inv(ll n)
{
    return po(n, MOD-2);
}
 
 
const int LIM = 2e6 + 5;
 
vector<int> facs(LIM), invfacs(LIM);
 
void init()
{
    facs[0] = 1;
    for (int i = 1; i<LIM; i++) facs[i] = mul(facs[i-1], i);
    invfacs[LIM-1] = inv(facs[LIM-1]);
    for (int i = LIM-2; i>=0; i--) invfacs[i] = mul(invfacs[i+1], i+1);
}
 
int nCr(int n, int k)
{
    if (n<k) return 0;
    if (n<0 || k<0) return 0;
    return mul(facs[n], mul(invfacs[k], invfacs[n-k]));
}
 
int nPr(int n, int k)
{
    if (n<k) return 0;
    if (n<0 || k<0) return 0;
    return mul(facs[n],invfacs[n-k]);
}
 
int gcd(int a , int b){
	if(a == 0)return 0;
	if(b == 0)return 1;
	
 
	if(a >=b){
		int r = a%b;
		int k = a/b;
		if(k%2 == 1){
			return gcd(b , r) + k + k /2;
		}
		else return gcd(r , b) + k + k /2;
	}
	return 1 + gcd(b , abs(a - b));
}
 
/*
auto fun = [&](){
	
};
*/
 
// https://discuss.codechef.com/t/segment-tree-problems-of-codeforces-edu-with-code-and-some-explanation/82461/5
// https://docs.google.com/document/d/1E8j0FCoNbdptnaPxwmeaRqp6UkTGPg-6NUjLGJDNGMI/edit




// Solution part


vector<int> adj[MAXN];

int ans = -1;
vector<int> has_4(MAXN);
int dp[MAXN];
void dfs(int v , int p){
	
	vector<pair<int ,int > > child_sz;
	for(auto u : adj[v]){
		if(u == p)continue;
		dfs(u , v);
		child_sz.push_back({dp[u] , u});
	}
	sort(child_sz.begin() , child_sz.end());
	
	bool ok = false;
	// cout << v <<" ";
	if(sz(child_sz) > 2){
		has_4[v] = true;
		for(int i = 0 ;i <3 ;i++){
			auto it = child_sz.back();
			// cout << it.second <<" ";
			child_sz.pop_back();
			dp[v]+=it.first;
			ok|=(has_4[it.second]);
		}
		if(sz(child_sz)){
			// cout << v <<" 4";
			ans = max(ans , dp[v] + child_sz.back().first);
		}
	}
	else if(sz(child_sz) > 0){
		auto it = child_sz.back();
		if(has_4[it.second])ans = max(ans , it.first + 1);
	}
	// cout <<"\n";
}


void solve(){	
	int n ;cin >> n;
	char C[n][n];
	for(int i =0 ;i < n;i++){
		for(int j =0 ;j < n ;j++){
			cin >> C[i][j];
		}
	}
	
	vector<vector<int> > dist(n , vector<int>(n , INT_MAX));
		
	queue<pair<int ,int > > que;
	
	for(int i =0 ;i < n;i++){
		que.push({i , i});
		dist[i][i] = 0;
	}
	for(int i = 0;i < n;i++){
		for(int j = 0 ;j <n ;j++){
			if(j!=i && C[i][j] !='-'){
				que.push({i , j});
				dist[i][j] = 1;
			}
		}
	}
	
	
	while(que.empty() == false){
		auto [i , j] = que.front();
		que.pop();
		for(int k = 0 ; k < n ;k++){
			for(int l = 0 ;l < n ;l++){
				if(C[k][i]!='-' && C[j][l]!='-' && C[k][i] == C[j][l] && dist[k][l] == INT_MAX){
					que.push({k , l});
					dist[k][l] = dist[i][j] + 2;
				}
			}
		}
	}
	
	for(int i =0 ;i < n;i++){
		for(int j =0 ;j < n;j++){
			cout << (dist[i][j] == INT_MAX ? -1 : dist[i][j])<<" \n"[j == n - 1];
		}
	}
}
 
// a is the len of the max diameter;
// the shortest diameter is len(a + 1)/2 
 
void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}
 
int main(){
	
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    // setIO("Walk");
    // init();
    
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}