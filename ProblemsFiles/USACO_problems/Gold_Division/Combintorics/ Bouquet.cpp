#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const ll MOD = 1000000007;
const int mod = 998244353;
const int inf = 1e9;
const ll INF = 1e18;
const int N = 200005;

long long binpow(long long a, long long b , long long MOD) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2 , MOD);
    if (b % 2)
        return res%MOD* res%MOD * a%MOD;
    else
        return res%MOD* res%MOD;
}



//https://codeforces.com/contest/1462/problem/F

ll C(ll a , ll b){
	ll ans = 1;
	for(ll i = a ,j = 1 ;j<=b ;j++,i--){
		ans *=i;
		ans%=MOD;
		ans*=binpow(j , MOD-2 , MOD);
		ans%=MOD;
	}
	return ans ;
}

void solve(){
	ll n , a, b;cin >> n >> a >>b;
	cout << (binpow(2LL, n , MOD) - C(n , a) - C(n , b) + MOD * 10 )%MOD -1 <<"\n";
}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // init();
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}