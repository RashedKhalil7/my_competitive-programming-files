#include<bits/stdc++.h>

using namespace std;

#define ll long long 
#define sz(x) int(x.size())
const int MOD = 998244353;

long long mul(ll a, ll b) {
    return (1LL * a%MOD * b%MOD) % MOD;
}
 
long long add(ll a, ll b) {
    ll s = (a+b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
ll sub(ll a, ll b) {
    ll s = (a+MOD-b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
long long po(ll a, ll deg)
{
    if (deg==0) return 1;
    if (deg%2==1) return mul(a, po(a, deg-1));
    int t = po(a, deg/2);
    return mul(t, t);
}
 
long long inv(ll n)
{
    return po(n, MOD-2);
}
 
 
const int LIM = 4e6 + 5;
 
vector<long long > facs(LIM), invfacs(LIM);
 
void init()
{
    facs[0] = 1;
    for (int i = 1; i<LIM; i++) facs[i] = mul(facs[i-1], i);
    invfacs[LIM-1] = inv(facs[LIM-1]);
    for (int i = LIM-2; i>=0; i--) invfacs[i] = mul(invfacs[i+1], i+1);
}
 
long long nCr(int n, int k)
{
    if (n<k) return 0;
    if (n<0 || k<0) return 0;
    return mul(facs[n], mul(invfacs[k], invfacs[n-k]));
}

void solve(){
	init();
	long long a , b , c ,d ; 
	cin >> a >> b >> c >> d;
	
	long long ans = 0;
	for(int i =0 ;i <=b ;i++){
		ans = add(ans , mul(nCr(a + b - i - 1 , a - 1) , nCr(c + d + i , c)));
	}
	cout << ans <<"\n";
}
	
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int tc = 1;
	// cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}