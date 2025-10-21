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
 
const int MAXN = 400005 , INF = 1e9 , MOD = 1e9 + 7;//998244353 1e9 + 7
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
 
// https://discuss.codechef.com/t/segment-tree-problems-of-codeforces-edu-with-code-and-some-explanation/82461/5
// https://docs.google.com/document/d/1E8j0FCoNbdptnaPxwmeaRqp6UkTGPg-6NUjLGJDNGMI/edit

struct node{
	int mx = 0 , second_mx =0, mx_count =0  ,second_mx_count = 0;
};

int a[4*MAXN] ;
node T[4*MAXN];

node combine(node a , node b){
	if(a.mx > b.mx){
		if(a.second_mx > b.mx){
			
		}
		else if(a.second_mx < b.mx){
			a.second_mx = b.mx;
			a.second_mx_count = b.mx_count;
		}
		else if(a.second_mx == b.mx){
			a.second_mx_count+=b.mx_count;
		}
		return a;
	}
	else if(a.mx < b.mx){
		if(b.second_mx > a.mx){
			
		}
		else if(b.second_mx < a.mx){
			b.second_mx = a.mx;
			b.second_mx_count = a.mx_count;
		}
		else if(b.second_mx == a.mx){
			b.second_mx_count+=a.mx_count;
		}
		return b;
	}
	else{
		a.mx_count+=b.mx_count;
		if(a.second_mx == b.second_mx)a.second_mx_count+=b.second_mx_count;
		else if(a.second_mx <b.second_mx){
			a.second_mx = b.second_mx;
			a.second_mx_count = b.second_mx_count;
		}
		return a;
	}
}
 
void build(int p ,int l , int r){
	if(l == r){
		node val;
		T[p]= val;
		return ;
	}
	int mid =(l+r)/2;
	build(2*p+1 , l , mid);
	build(2*p+2 , mid+1 ,r);
	T[p] = combine(T[2*p+1],T[2*p+2]);
}
 
void update(int p ,int pos , int l , int r,node val){
	if( l == r){
		T[p] =val;
		return ;
	}
	int mid = (l+r)/2;
	if(pos<=mid){
		update(2*p+1 , pos , l , mid , val);
	}
	else {
		update(2*p+2 , pos , mid+1 ,r , val);
	}
	T[p] = combine(T[2*p+1],T[2*p+2]);
	
}
node query(int p , int l , int r ,int qs ,int qe){
	node val ;
	if(l > qe || r <qs)return val;
	else if(qs<=l && r <=qe)return T[p];
	int mid = (l+r)/2;
	return combine(query(2*p+1 ,l , mid , qs ,qe) , query(2*p+2 , mid+1 ,r ,qs ,qe));
}
 
 
 
void solve(){
	
	int n , Q;
	cin >> n >> Q;
	for(int i =0 ;i < n;i++){
		int x ; cin >> x;
		node val = {x , 0 , 1 , 0};
		update(0 , i , 0 , n - 1 , val);
	}
	
	while(Q--){
		int type , l , r;
		cin >> type >> l >> r;
		if(type == 1){
			node val = {r , 0 , 1 , 0};
			update(0 , l-1 , 0 , n -1 , val);
		}
		else{
			cout <<(query(0 , 0 , n -1 , l-1 , r -1).second_mx_count)<<"\n";
		}
	}
	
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