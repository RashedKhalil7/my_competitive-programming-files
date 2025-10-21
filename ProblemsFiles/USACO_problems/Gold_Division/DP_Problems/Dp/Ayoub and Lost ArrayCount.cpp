#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =2000005;
const int inf = 1e9;
const ll INF = 1e18;

//helper
int Bit(int mask, int b) { return (mask >> b) & 1; }
// product any coprime with n produces integer coprime with n fact.


int n , l , r , fre[3];
ll DP[N][3];
ll dp(int idx , int s){
	if(idx == n){
		// cout <<s <<" ";
		return s == 0;
	}
	ll &ret = DP[idx][s];
	if(ret!=-1)return ret;
	ret =0;
	for(int i =0 ; i<3 ;i++){
		ret+=(dp(idx+1 , (s+i)%3)%MOD*fre[i]%MOD)%MOD;
		ret%=MOD;
	}
	return ret;
}
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
	cin >> n >> l >> r;
	int li = l , ri = r;
	int mu = (ri/3) - (li-1)/3;
	while(l%3){
		fre[l%3]++;
		l++;
	}
	while(r%3){
		fre[r%3]++;
		r--;
	}
	fre[0]+=mu;
	fre[1]+=mu-1;
	fre[2]+=mu-1;
	memset(DP , -1 , sizeof DP);
	ll ans = dp(0 , 0)%MOD;
	cout << ans ;
}