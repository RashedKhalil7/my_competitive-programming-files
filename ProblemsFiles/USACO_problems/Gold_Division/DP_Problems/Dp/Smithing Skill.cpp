#include<bits/stdc++.h>

using namespace std;


#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>

using Tree =
    tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
    
typedef tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset;
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)


#define ll long long
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()

const int MAXN = 100005 , MOD = 1e9 + 7;
int dx[] = {1 , -1 , 1 , -1};
int dy[] = {1 , -1 , -1 , 1};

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
int mul(int a, int b) {
    return (1LL * a * b) % MOD;
}
 
int add(int a, int b) {
    int s = (a+b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int sub(int a, int b) {
    int s = (a+MOD-b);
    if (s>=MOD) s-=MOD;
    return s;
}
 
int po(int a, ll deg)
{
    if (deg==0) return 1;
    if (deg%2==1) return mul(a, po(a, deg-1));
    int t = po(a, deg/2);
    return mul(t, t);
}
 
int inv(int n)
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


void solve(){
	int n , m;
	cin >> n >> m;
	ll a[n] , b[n];
	ll max_val = 0;
	for(int i = 0;i < n ;i++){
		cin >> a[i];
		max_val = max(max_val , a[i]);
	}	
	
	for(int i =0 ;i <n ; i++){
		cin >> b[i];
	}
	
	vector<ll>arr(max_val * 2 + 1 ,MOD);
	for(int i = 0; i< n; i++){
		arr[a[i]] = min(a[i] - b[i] , arr[a[i]]);
	}
	
	for(int i =1 ;i<=2 * max_val ;i++){
		arr[i] = min(arr[i] , arr[i - 1]);
	}
	
	ll dp[2 * max_val + 1];
	memset(dp , 0 , sizeof dp);
	
	for(int i = 1; i <=2 * max_val ;i++){
		if(i - arr[i] >=0)
			dp[i] = dp[i - arr[i]] + 1;
	}
	
	ll total_sum = 0;
	for(int i = 0 ;i < m; i++){
		ll x ; cin >> x;
		ll cur_sum = 0;
		if(x > max_val){
			cur_sum = (x - max_val)/arr[max_val];
			x -=cur_sum * arr[max_val];
		}
		
		total_sum +=dp[x] + cur_sum; 
	}
	cout <<total_sum * 2<<"\n";
}

int main(){
	
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    // init();
    // freopen("shakehand.in" , "r" , stdin);
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}