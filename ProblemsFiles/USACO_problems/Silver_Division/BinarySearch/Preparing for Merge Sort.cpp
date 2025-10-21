#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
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

void solve(){
	int n ; cin >> n;
	vector<vector<int> > ans;
	for(int i =0 ; i < n ;i++){
		int a ;cin >> a;
		int l =0 , r= sz(ans);
		while(l<r){
			int mid =(l+r)/2;
			if(ans[mid].back() < a)r = mid;
			else l = mid +1;
		}
		if(sz(ans)==r){
			ans.push_back({a});
		}
		else ans[r].push_back(a);
	}
	for(auto it : ans){
		for(auto cnt : it)cout << cnt <<" ";
		cout <<"\n";
	}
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