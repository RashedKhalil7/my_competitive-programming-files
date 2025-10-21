#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define endl "\n"
const double eps = 10e-7;
const int MOD = 1000000007;
const int mod = 998244353;
const int inf = 1e9;
const ll INF = 2e18;
const int N = 1000005;
 
int cbit(int x){
	return __builtin_popcount(x);
}
ll cbitll(ll x ){
	return __builtin_popcountll(x);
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
 
 
// 1500 consecutive integers always contain at least one prime
// special cases && implementation
// https://codeforces.com/contest/448 T.T.C
// https://discuss.codechef.com/t/segment-tree-problems-of-codeforces-edu-with-code-and-some-explanation/82461/5
// https://docs.google.com/document/d/1E8j0FCoNbdptnaPxwmeaRqp6UkTGPg-6NUjLGJDNGMI/edit
// recursive string 


pair<ll , ll > dp[101][101];
int n ;
void solve(){
	while(cin >> n){
		vector<ll> a(n);
		for(int i =0; i <n ;i++)cin >> a[i];
		for(int i =0 ;i < n;i++){
			dp[i][i].first = a[i];
			dp[i][i].second = 0;
		}
		
		for(int len = 2 ;len <= n;len++){
			for(int i =0 ;i < n - len+1;i++){
				int j = i + len - 1;
				pair<ll , ll > it = make_pair(1e18 , 1e18);
				for(int k  =i ; k < j ;k++){
					ll s = (dp[i][k].second + dp[k+1][j].second + (dp[i][k].first * dp[k+1][j].first));
					pair<ll ,ll> a1 = {(dp[i][k].first+dp[k+1][j].first)%100 , s};
					if(it.second > s){
						it = a1;
					}
				}
				dp[i][j] = it;
			}
		}
		
		cout << dp[0][n-1].second<<"\n";
		
	}
}
 
void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
   // setIO("moocast");
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}