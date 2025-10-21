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
const int N = 100005;
 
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
// https://codeforces.com/contest/977/problem/F
// https://discuss.codechef.com/t/segment-tree-problems-of-codeforces-edu-with-code-and-some-explanation/82461/5
// https://docs.google.com/document/d/1E8j0FCoNbdptnaPxwmeaRqp6UkTGPg-6NUjLGJDNGMI/edit


int T[4*N] , a[4*N];


void update(int p ,int pos , int l ,int r){
	if(l == r){
		T[p] =1;
		return;
	}
	int mid = (l+r)/2;
	if(pos<=mid){
		update(2*p+1 , pos , l , mid);
	}
	else update(2*p+2 , pos , mid+1 ,r);
	T[p] = T[2*p+1] + T[2*p+2];
}

int query(int p , int l , int r ,int qs ,int qe){
	if(l > qe || r <qs)return 0;
	else if(qs<=l && r <=qe)return T[p];
	int mid = (l+r)/2;
	return query(2*p+1 ,l , mid , qs ,qe) + query(2*p+2 , mid+1 ,r ,qs ,qe);
}
void solve(){
	int n ; cin >> n;
	for(int i =1 ;i <=n ;i++)cin >> a[i];
	for(int i =1 ;i <=n;i++){
		cout <<query(0 , 0 , n , a[i]+1 , n)<<" ";
		update(0 , a[i] ,0 ,n);
	}
	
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