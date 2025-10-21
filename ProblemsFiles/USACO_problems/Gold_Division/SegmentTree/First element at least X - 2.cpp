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


int a[4*N] , tree[4*N];

void build(int p , int l , int r){
	if(l == r){
		tree[p] = a[l];
		return;
	}
	int mid = l+(r-l)/2;
	build(2*p+1 , l , mid);
	build(2*p+2 , mid+1 ,r);
	tree[p] = max(tree[2*p+1] , tree[2*p+2]);
}

void update(int p , int pos , int val , int l , int r){
	if( l ==r){
		tree[p] = val;
		return;
	}
	int mid = l+(r-l)/2;
	if(pos<=mid){
		update(2*p+1 , pos , val ,l , mid );
	}
	else{
		update(2*p+2 , pos , val , mid+1 ,r);
	}
	tree[p] = max(tree[2*p+1] , tree[2*p+2]);
}

int query(int p , int l , int r ,int ql  ,int x){
	if(l == r){
		if(l <ql || tree[p]<x)return -1;
		return r;
	}
	
	int mid = l+(r-l)/2;
	int q1 =-1 , q2 =-1;
	if(tree[2*p+1] >=x && mid>=ql){
		q1 = query(2*p+1 , l , mid , ql ,x);
		if(q1 == -1){
			q2 = query(2*p+2 , mid+1 ,r , ql ,x);
		}
	}
	else q2 = query(2*p+2 , mid+1 ,r , ql ,x);
	if(q1==-1)return q2;
	else return q1;
}
void solve(){
	int n , q ; cin >>n >>q;
	for(int i =0 ;i <n ;i++)cin >> a[i];
	while(cbit(n)!=1)n++;
	build(0 , 0 , n-1);
	while(q--){
		int idx ; cin >> idx;
		if(idx ==1){
			int pos , val; cin >> pos >> val;
			update(0 , pos , val , 0 , n-1);
		}
		else{
			int l ,x ; cin >> x>> l;
			cout <<query(0 , 0 , n-1 , l,x)<<"\n";
		}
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