#include<bits/stdc++.h>

using namespace std;


#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template<typename T>

using orderedMultiset = tree<T ,null_type,less_equal<T>, rb_tree_tag,tree_order_statistics_node_update>;
    
typedef tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset;
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)


#define ll long long
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
typedef priority_queue<int> pq_max;
typedef priority_queue<int, vector<int>, greater<int>> pq_min;

const int MAXN = 100005 , INF = 1e9 , MOD = 1e9 + 7;//998244353 1e9 + 7
const ll inf = 1e18;
int dx[] = {1 , -1 , 0 , 0 ,1 , -1 , 1 , -1};
int dy[] = {0 , 0 , 1 , -1 ,1 , -1 , -1 , 1};

// fast power
long long binpow(long long a, long long b , long long MOD) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2 , MOD);
    if (b % 2)
        return res%MOD* res%MOD * a%MOD;
    else
        return res%MOD* res%MOD;
}
int mul(ll a, ll b) {
    return (1LL * a * b) % MOD;
}
 
int add(ll a, ll b) {
    int s = (a+b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int sub(ll a, ll b) {
    int s = (a+MOD-b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int po(ll a, ll deg)
{
    if (deg==0) return 1;
    if (deg%2==1) return mul(a, po(a, deg-1));
    int t = po(a, deg/2);
    return mul(t, t);
}
 
int inv(ll n)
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

int gcd(int a , int b){
	if(a == 0)return 0;
	if(b == 0)return 1;
	

	if(a >=b){
		int r = a%b;
		int k = a/b;
		if(k%2 == 1){
			return gcd(b , r) + k + k /2;
		}
		else return gcd(r , b) + k + k /2;
	}
	return 1 + gcd(b , abs(a - b));
}

/*
auto fun = [&](){
	
};
*/




int a[4*MAXN] , trees[4*MAXN];

int sum(int a,  int b){
	return a + b;
}
void build(int p , int l , int r){
	if(l == r){
		trees[p] = a[l];
		return;
	}
	int mid = (l+r)/2;
	build(2*p , l , mid);
	build(2*p+1 , mid+1 ,r);
	trees[p] = sum(trees[2*p] , trees[2*p+1]);
}

void update(int p , int pos , int val , int l , int r){
	if( l ==r){
		trees[p] = val;
		return;
	}
	int mid = (l+r)/2;
	if(pos<=mid){
		update(2*p , pos , val ,l , mid );
	}
	else{
		update(2*p+1 , pos , val , mid+1 ,r);
	}
	trees[p] = sum(trees[2*p+1] , trees[2*p]);
}

int query(int p , int l , int r ,int x){
	if(l == r){
		return r;
	}
	
	int mid = (l+r)/2;
	int q1 = -1 , q2 = -1;
	if(trees[2*p + 1] >x){
		return query(2*p+1 , mid+1 ,r , x);
	}
	else{
		return query(2*p, l, mid , x - trees[2*p + 1]);
	}
}

void solve(){
	int n;
	cin >> n;
	
	for(int i =0 ;i < n;i++)cin >> a[i];
	
	for(int i =0 ;i < n;i++){
		update(1 , i , 1 , 0 , n -1);
	}
	
	reverse(a , a+n);
	vector<int> ans;
	for(int i =0 ; i < n; i++){
		int val = query(1 , 0 , n - 1 , a[i]);
		ans.push_back(val+1);
		update(1 , val , 0 , 0 , n - 1);
	}
	reverse(ans.begin() ,ans.end());
	for(auto it : ans)cout <<it <<" ";
	
}


// a is the len of the max diameter;
// the shortest diameter is len(a + 1)/2 

void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

int main(){
	
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    // setIO("Walk");
    // init();
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}