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

string s ;
ll tree[4*N] , v[4*N];
void build(int pos , int l , int r){
	if(l == r){
		v[l] = s[l]-'a';
		ll x = 0 ;
		tree[pos] = (x |(1 <<(v[l])));
		return ;
	}
	int mid = (l+r)/2;
	build(pos*2+1 , l , mid);
	build(2*pos+2 , mid+1 , r);
	tree[pos] = (tree[2*pos+1] | tree[2*pos+2]);
	return ;
}

void update(int p , int pos ,char val , int l , int r){
	if(l == r){
		ll x = 0;
		s[pos] = val;
		v[l] = val -'a';
		tree[p] = (x |(1 << (v[l])));
		return ;
	}
	else{
		int mid = (l+r)/2;
		if(pos <=mid){
			update(2*p+1 , pos , val, l , mid);
		}
		else{
			update(2*p+2 , pos , val , mid+1 , r);
		}
		tree[p] = (tree[2*p+1] | tree[2*p+2]);
		return ;
	}
}

ll query(int p , int l , int r, int ql , int qr){
	if(l >qr || r <ql)return 0;
	else if(l>=ql && r<=qr)return tree[p];
	else{
		int mid = (l+r)/2;
		return query(p*2+1 , l , mid , ql , qr)|query(2*p+2 , mid+1 ,r , ql , qr);
	}
}
void solve(){
	cin >> s;
	while(cbit(sz(s))!=1)s.push_back('a');
	int n = sz(s);
	build(0 , 0 , n-1);
	int q; cin >> q;
	while(q--){
		int f ;cin >> f;
		if(f==1){
			int pos;
			char c;
			cin >> pos >> c;
			pos--;
			update(0 , pos, c, 0 , n-1);
		}
		else{
			int l , r ;cin >> l >>r;
			l--;r--;
			cout <<cbit(query(0 , 0 , n-1 , l , r)) <<"\n";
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