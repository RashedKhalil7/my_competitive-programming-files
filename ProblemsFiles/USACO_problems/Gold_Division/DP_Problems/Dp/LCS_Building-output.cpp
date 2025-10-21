#include<bits/stdc++.h>

using namespace std;
#define sz(x) int(x.size())
#define ll long long 

const int MAXN = 1e6 + 5;
const int MOD = 998244353; 

long long add(long long x ,long long y){
	return (x%MOD + y%MOD)%MOD;
}

int fast_fact[MAXN];

void fast_factorization(){
	for(int i = 2; i<MAXN;i++){
		if(fast_fact[i] ==0){
			for(int j = i ;j <MAXN;j+=i)fast_fact[j] =i;
		}
	}	
}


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

void solve(){
	string s , t;
	cin >> s >>t;
	int n = sz(s) , m = sz(t);
	int dp[n+1][m+1];
	memset(dp , 0 , sizeof dp);
	
	for(int i = 0 ;i <n ;i++){
		for(int j =0 ; j < m; j++){
			if(s[i]==t[j])dp[i+1][j+1] = max(dp[i+1][j+1] , dp[i][j]+1); 
			else{
				
				dp[i + 1][j+1] = max(dp[i + 1][j+1] , dp[i+1][j]);
				dp[i + 1][j+1] = max(dp[i+1][j + 1] , dp[i][j+1]);
			}
		}
	}
	
	int N = n , M = m;
	string ans = "";
	while(N && M){
		if(s[N-1] == t[M-1]){
			N--;
			M--;
			ans.push_back(s[N]);
		}
		else if(dp[N][M-1] < dp[N - 1][M])N--;
		else M--;
	}
	reverse(ans.begin() ,ans.end());
	cout <<ans<<"\n";
}
	
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	fast_factorization();
	int tc = 1;
	// cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}