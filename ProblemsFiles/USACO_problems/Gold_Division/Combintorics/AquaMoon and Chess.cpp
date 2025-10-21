#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 998244353;
const int mod = 1000000007;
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

int MaxDiv[1000005];
void FastFactor(){
	for(int i = 2 ;i < 1000001 ;i++){
    	if(MaxDiv[i]==0){
    		for(int j =i ;j <1000001; j+=i)MaxDiv[j] = i;
    	}
    }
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

void solve(){
	int n ; cin >> n;
	string s ; cin >> s;
	int consectiveOne =0 , Zero = 0;
	for(int i=0 ;i < n;i++){
		if(s[i]=='0')Zero++;
		else if(i+1 < n && s[i+1]=='1'){
			consectiveOne ++;
			i++;
		}
	}
	int ans = nCr(Zero+consectiveOne , Zero);
	cout << ans <<"\n";
}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    init();
    int tc =1 ;
    cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}