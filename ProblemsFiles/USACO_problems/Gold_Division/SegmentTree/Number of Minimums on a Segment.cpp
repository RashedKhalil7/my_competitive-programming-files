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
const int N = 400005;
 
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

pair<int , int> tree[4*N];
int a[4*N];
void build(int pos , int l , int r){
	if(l == r){
		tree[pos].first = a[l];
		tree[pos].second = 1;
		return ;
	}
	int mid = (l+r)/2;
	build(pos*2+1 , l , mid);
	build(2*pos+2 , mid+1 , r);
	auto x = tree[2*pos+1] , y = tree[2*pos+2];
	if(x.first < y.first)tree[pos] = x;
	else if(x.first> y.first)tree[pos] = y;
	else tree[pos] = make_pair(x.first , x.second+y.second);
	return ;
}

void update(int p , int pos ,int val , int l , int r){
	if(l == r){
		tree[p] = make_pair(val , 1);
		a[l] = val;
		return;
	}
	else{
		int mid = (l+r)/2;
		if(pos <=mid){
			update(2*p+1 , pos , val, l , mid);
		}
		else{
			update(2*p+2 , pos , val , mid+1 , r);
		}
		auto x = tree[2*p+1] , y = tree[2*p+2];
		if(x.first < y.first)tree[p] = x;
		else if(x.first> y.first)tree[p] = y;
		else tree[p] = make_pair(x.first , x.second+y.second);
		return ;
	}
}

pair<int , int > query(int p , int l , int r, int ql , int qr){
	if(l >qr || r <ql)return make_pair(INT_MAX ,1 );
	else if(l>=ql && r<=qr)return tree[p];
	else{
		int mid = (l+r)/2;
		auto left = query(p*2+1 , l , mid , ql , qr);
		auto right =query(2*p+2 , mid+1 ,r , ql , qr);
		if(left.first <right.first){
			return left;
		}
		else if(right.first < left.first)return right;
		else return make_pair(right.first , right.second+left.second);
	}
}
void solve(){
	int n , q; cin >>n >> q;
	for(int i =0 ;i <4*N;i++){a[i] =INT_MAX ;tree[i] = make_pair(INT_MAX , 0);}
	for(int i =0 ;i < n;i++)cin >> a[i];
	while(cbit(n)!=1)n++;
	build(0 , 0 ,n-1);
	while(q--){
		int f ;cin >> f;
		if(f==1){
			int pos;
			int val;
			cin >> pos >> val;
			update(0 , pos, val, 0 , n-1);
		}
		else{
			int l , r ;cin >> l >>r;
			r--;
			auto ans = query(0 , 0 , n-1 , l , r);
			cout <<ans.first <<" "<<ans.second<<"\n";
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
   // setIO("fenceplan");
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}