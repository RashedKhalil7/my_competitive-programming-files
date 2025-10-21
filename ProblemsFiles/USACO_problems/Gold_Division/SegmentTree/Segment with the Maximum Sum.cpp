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



struct node {
   ll sufsum,pfxsum,bestsum,allsum;
};
node tree[4*N];
vector<ll> a(2*N , -1e9);
node merge(node a , node b){
	node p;
	p.sufsum = max(b.sufsum , b.allsum + a.sufsum);
	p.pfxsum = max(a.pfxsum , a.allsum + b.pfxsum);
	p.bestsum = max({a.bestsum , b.bestsum , a.sufsum + b.pfxsum});
	p.allsum = a.allsum + b.allsum;
	return p;
}

void build(int p , int l , int r){
	if(l == r){
		tree[p].bestsum = max(0LL, a[l]);
		tree[p].allsum = a[l];
		tree[p].pfxsum = max(0LL , a[l]);
		tree[p].sufsum = max(0LL, a[l]);
		return ;
	}
	int mid =(l +r)/2;
	build(2*p+1 , l , mid);
	build(2*p+2 , mid+1 ,r);
	tree[p] = merge(tree[2*p+1] , tree[2*p+2]);
}

void update(int p , int pos , ll val , int l , int r){
	if(l == r){
		a[l] = val;
		tree[p].bestsum = max(0LL ,val);
		tree[p].allsum = val;
		tree[p].pfxsum = max(0LL , val);
		tree[p].sufsum = max(0LL , val);
		return ;
		
	}
	int mid = (l+r)/2;
	if(mid>=pos){
		update(2*p+1 , pos , val , l , mid);
	}
	else{
		update(2*p+2 , pos,  val , mid+1 ,r);
	}
	tree[p] = merge(tree[2*p+1] , tree[2*p+2]);	
}
node query(int p , int l , int r , int qs , int qe){
	if(qs>r || qe <l){
		node null;
		return null;
	}
	else if(qs>=l && qe>=r){
		return tree[p];
	}
	else{
		int mid =(l+r)/2;
		return merge(query(2*p+1 , l , mid , qs , qe) , query(2*p+2 , mid+1 ,r , qs , qe));
	}
}

void solve(){
	int n , q ; cin >>n >>q;
	for(int i =0 ;i <n ;i++)cin >> a[i];
	while(cbit(n)!=1)n++;
	build(0 , 0 , n-1);
	while(q--){
		int l ;
		ll r; cin >> l >>r;
		update(0 , l-1 , r ,0 , n-1 );
		node ans = query(0 ,0 , n-1 , 0 , n-1);
		cout << ans.bestsum <<"\n";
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