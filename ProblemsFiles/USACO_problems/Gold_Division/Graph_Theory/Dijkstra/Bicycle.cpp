#include<bits/stdc++.h>

using namespace std;


#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>

using Tree =
    tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
    
typedef tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset;
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)


#define ll long long
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}

const int MAXN = 200005 , MOD = 1e9 + 7;
int dx[] = {1 , -1 , 1 , -1};
int dy[] = {1 , -1 , -1 , 1};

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
int mul(int a, int b) {
    return (1LL * a * b) % MOD;
}
 
int add(int a, int b) {
    int s = (a+b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int sub(int a, int b) {
    int s = (a+MOD-b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int po(int a, ll deg)
{
    if (deg==0) return 1;
    if (deg%2==1) return mul(a, po(a, deg-1));
    int t = po(a, deg/2);
    return mul(t, t);
}
 
int inv(int n)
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


const ll inf = 1e16;
void solve(){
	int n , m;
	cin >> n >> m;
	vector<pair<int, int > > adj[n];
	for(int i = 0; i< m ;i++){
		int u , v , w;
		cin >> u >> v >> w;
		u--,v--;
		adj[u].push_back({v, w});
		adj[v].push_back({u ,w});
	}
	
	vector<int> s(n);
	for(auto &i : s)cin >> i;
	
	vector<vector<ll> > dist(n , vector<ll>(1001 , inf));
	vector<vector<bool>> vis(n , vector<bool>(1001 , false));
	
	priority_queue<array<int, 3>> pq;
	
	pq.push({0 , 0 , s[0]});
	dist[0][s[0]] = 0;
	
	while(pq.empty() == false){
		int u = pq.top()[1] , k = pq.top()[2];
		pq.pop();
		
		if(dist[u][k] == inf || vis[u][k] == true)continue;
		vis[u][k] = true;
		
		for(auto it : adj[u]){
			int v = it.first , w = it.second;
			int c = min(s[v] , k);
			if(dist[v][c] > dist[u][k] + 1LL * k * w){
				dist[v][c] = dist[u][k] + 1LL * k *w;
				pq.push({- dist[v][c] , v, c});
			}
		}
	}
	
	ll ans = inf;
	for(int i = 1; i<=1000 ;i++){
		ans = min(ans , dist[n - 1][i]);
	}
	
	cout << ans <<"\n";
}


int main(){
	
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    // init();
	int multitest = 1;
	cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}