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
 
 
// special cases && implementation
// https://codeforces.com/contest/448 T.T.C
// https://codeforces.com/contest/977/problem/F
// https://discuss.codechef.com/t/segment-tree-problems-of-codeforces-edu-with-code-and-some-explanation/82461/5
// https://docs.google.com/document/d/1E8j0FCoNbdptnaPxwmeaRqp6UkTGPg-6NUjLGJDNGMI/edit

int DP[10][N];
int a[10];

void build(int  i ,int j){
	if(i == 0 || j ==0)return ;
	if(j - a[i-1] >=0 && DP[i-1][j] <= DP[i][j - a[i-1]]+1){
		cout << i;
		build(i , j - a[i-1]);
	}
	else{
		build(i-1 , j);
	}
}
void solve(){
	int n , k =9;
	cin >> n;
	for(int i =0 ;i <k ;i++)cin >> a[i];
	
	for(int i =1 ;i <=k ;i++){
		for(int j =1 ;j<=n ;j++){
			DP[i][j] = max(DP[i-1][j] , DP[i][j-1]);
			if(j - a[i-1] >=0)DP[i][j] = max(DP[i][j] , DP[i][j-a[i-1]]+1);
		}
	}
	if(DP[9][n]){
		build(9 , n);
	}
	else cout << -1;
	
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