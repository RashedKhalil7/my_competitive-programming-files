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
const int N = 200005;
 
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


int tree[4*N] , a[4*N];


void build(int p , int l , int r){
	if( l == r){
		tree[p] =1;
		return ;
	}
	int mid = (l+r)/2;
	build(2*p+1 , l , mid);
	build(2*p+2 , mid+1 ,r);
	tree[p] = tree[2*p+1] + tree[2*p+2];
}
void update(int p , int l ,int r , int pos ,int val){
	if(l == r){
		tree[p] =val;
		return;
	}
	int mid = (l+r)/2;
	if(pos<=mid){
		update(2*p+1 ,l , mid , pos , val);
	}
	else update(2*p+2 ,mid+1 , r , pos ,val);
	tree[p] = tree[2*p+1] + tree[2*p+2];
}

int sum(int p , int l ,int r ,int qs , int qe){
	if(qs>r || qe <l)return 0;
	else if(qs<=l && r <=qe)return tree[p];
	int mid = (l+r)/2;
	return sum(2*p+1 , l , mid , qs , qe) + sum(2*p+2 , mid+1 ,r ,qs, qe);
}

void solve(){
	int n ; cin >> n;
	for(int i =1 ;i <=2*n ;i++)cin >> a[i];
	unordered_map<int , int > umap;
	vector<int> ans(n+1);
	for(int i =1 ;i<=2*n ;i++){
		if(umap.find(a[i])!=umap.end()){
			int pos = umap[a[i]];
			umap.erase(a[i]);
			ans[a[i]] = sum(0 ,1 , 2*n , pos , i);
			update(0 , 1 , n*2 , pos , 1);
		}
		else umap[a[i]] = i;
	}
	for(int i =1 ;i<=n ;i++)cout << ans[i]<<" ";
	
	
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