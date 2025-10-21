#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define sz(x) int(x.size())
// #define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define endl "\n"
const double eps = 10e-7;
const int MOD = 1000000007;
const int mod = 998244353;
const int inf = 1e9;
const ll INF = 2e18;
const int N = 200005;
 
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
 
 // https://codeforces.com/contest/1702/problems div3 to complete
// 1500 consecutive integers always contain at least one prime
// special cases && implementation
// https://codeforces.com/contest/448 T.T.C
// https://discuss.codechef.com/t/segment-tree-problems-of-codeforces-edu-with-code-and-some-explanation/82461/5
// https://docs.google.com/document/d/1E8j0FCoNbdptnaPxwmeaRqp6UkTGPg-6NUjLGJDNGMI/edit
// recursive string


void solve(){
	int N , K , D;
	cin >> N >> K >> D;
	ll a[N];
	for(int i =0 ;i <N ;i++)cin >>a[i];
	ll dp[N+1][K+1][D];
	memset(dp , -1 , sizeof dp);
	dp[0][0][0] = 0;
	
	for(int i =0 ;i < N ;i++){
		for(int j =0 ;j <K+1 ;j++){
			for(int k =0 ; k < D ;k++){
				if(dp[i][j][k] == -1)continue;
				
				// do not chose a_i item
				
				dp[i+1][j][k] = max(dp[i+1][j][k] , dp[i][j][k]);
				
				// chose a_i item
				
				if(j!=K){
					dp[i+1][j+1][(k+a[i])%D] = max(dp[i+1][j+1][(k+a[i])%D] , dp[i][j][k]+a[i]);
					cout << i+1 <<" "<<j+1 <<" "<<(k+a[i])%D <<"\n";
					cout << i <<" "<<j <<" "<<k <<"\n";
				}
			}
		}
	}
	
	cout << dp[N][K][0];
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
    // cin >> tc;
    while(tc--){
        solve();
    }
    return 0;
}