#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const double eps = 10e-7;
const int mod = 1000000007;
const ll MOD = 998244353;
const int inf = 1e9;
const ll INF = 2e18;
const int N = 200004;

int cbit(int x){
	return __builtin_popcount(x);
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


void solve(){
	
	// we accualy need to find any subsegment with positive sum
	// for this we search for a minimun sum and erase it from our prefix sum
	// and update the answer every time 
	int n , k;
	cin >> n >> k;
	vector<int> a(n);
	for(auto &it : a)cin >> it;
	int l =1 , r = n+1;
	while(r-l > 1){
		int mid =(l+r)/2;
		vector<int> b(n);
		for(int i = 0 ; i < n ;i++){
			if(a[i]>=mid)b[i] =1;
			else b[i] = -1;
		}
		for(int i =1; i < n ;i++)b[i]+=b[i-1];
		int mn =0 , mx = b[k-1];
		for(int i =k ;i < n ;i++){
			mn = min(mn , b[i-k]);
			mx = max(mx , b[i]-mn);
		}
		if(mx>0)l = mid;
		else r = mid;
	}
	cout << l;
}


void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}


int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
   // setIO("socdist");
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}