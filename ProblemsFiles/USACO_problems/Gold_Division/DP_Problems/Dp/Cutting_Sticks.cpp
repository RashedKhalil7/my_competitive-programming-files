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


int l ;
void solve(){
	while(cin >> l){
		if(l == 0)break;
		int n ; cin >> n;
		int a[n+2];
		int dp[n+3][n+3];
		for(int i =1 ;i <= n ;i++)cin >> a[i];
		a[0] =0;
		a[n+1] = l;
		for(int i =0 ;i <= n ;i++)dp[i][i+1] = 0;
		sort(a, a+n+2);
		for(int len = 2 ; len <= n+1 ;len++){
			for(int i=0 ; i<=(n+1-len) ;i++){
				int j = i + len;
				int ans = 1e9;
				dp[i][j] = INT_MAX;
				for(int k = i+1 ;k <j ;k++){
					dp[i][j] = min(dp[i][j] , dp[i][k] + dp[k][j] + (a[j] - a[i]));
				}
			}
		}
		cout <<"The minimum cutting is "<<dp[0][n+1]<<".\n";
		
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