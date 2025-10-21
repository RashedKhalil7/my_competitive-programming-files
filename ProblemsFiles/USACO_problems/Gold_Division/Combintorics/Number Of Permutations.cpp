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
const int N = 300004;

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

//https://codeforces.com/contest/1462/problem/F
// special cases && implementation

ll mul(ll a,  ll b){
	return (1LL*a%MOD * b%MOD)%MOD;
}


ll add(ll a, ll b){
	return (1LL*a%MOD + b%MOD)%MOD;
}
ll fact[N];
ll Cnt[3];
void solve(){
	int n ; cin >> n;
	vector< pair<int , int > > a(n);
	for(int i =0 ;i < n;i++)cin >> a[i].first >> a[i].second;
	fact[0] = fact[1] = 1;
	for(ll i =2 ;i <=n ;i++){
		fact[i] = mul(fact[i-1] , i);
	}
	ll total_Ans = fact[n];
	for(int x =0 ; x <2 ;x++){
		sort(a.begin() ,a.end());
		ll d =1;
		int l =0 , r =0;
		while(l < n){
			r = l+1;
			while(r < n && a[l].first == a[r].first)++r;
			d = mul(d  ,fact[r-l]);
			l = r;
			
		}
		for(int i =0 ;i <n ;i++)swap(a[i].first , a[i].second);
		Cnt[x] = d%MOD;
		total_Ans = add(total_Ans , MOD- Cnt[x]);
	}
	Cnt[2] =1;
	int l =0 , r =0;
	sort(a.begin() , a.end());
	while(l < n){
		r = l+1;
		while(r < n && a[l].first == a[r].first)++r;
		map<int, ll > mp;
		for(int i =l ; i <r ;i++)++mp[a[i].second];
		for(auto p : mp)
			Cnt[2] = mul(Cnt[2],fact[p.second]);
		l = r;
		Cnt[2]%=MOD;
	}
	for(int i =1 ;i <n ;i++)if(a[i-1].second > a[i].second)Cnt[2]=0;
	// cout << total_Ans <<" "<<Cnt[0] <<" "<<Cnt[1] <<" "<<d <<"\n";
	
	cout << (total_Ans +Cnt[2])%MOD;
	
	

}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}