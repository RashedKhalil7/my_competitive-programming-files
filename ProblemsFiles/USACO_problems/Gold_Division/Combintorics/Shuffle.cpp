#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int mod = 1000000007;
const int MOD = 998244353;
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
 

const int LIM = 1e6 + 5;
 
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

//https://codeforces.com/contest/1462/problem/F



void solve(){
	int n , k ; cin >>n >> k;
	string s; cin >> s;
	vector<int> p(n+1 ,0);
	for(int i =0 ;i < n; i++)p[i+1] = p[i] + (s[i] - '0');
	int ans =1;
	for(int i =0 ; i < n; i++){
		for(int j = i+1 ;j < n ;j++){
			int cnt = j-i+1;
			int cnt1 = p[j+1] - p[i];
			if(p[n] <k || cnt1>k)continue;
			cnt-=2;
			if(s[i]=='0')cnt1--;
			if(s[j]=='0')cnt1--;
			ans = (ans + nCr(cnt , cnt1)%MOD)%MOD;
		}
	}
	cout << ans ;
	
}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    init();
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}