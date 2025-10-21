#include<bits/stdc++.h>

using namespace std;


#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template<typename T>

using orderedMultiset = tree<T ,null_type,less_equal<T>, rb_tree_tag,tree_order_statistics_node_update>;
    
typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag, tree_order_statistics_node_update> ordered_multiset;
// Usage: insert, find, erase same as set;
// order_of_key(k): Number of items strictly smaller than k
// find_by_order(k): k-th element in a set (counting from zero)


#define ll long long
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
typedef priority_queue<int> pq_max;
typedef priority_queue<int, vector<int>, greater<int>> pq_min;

const int MAXN = 5000 , MOD = 1e9 + 7;//998244353 1e9 + 7
const ll inf = 1e18;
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

/*
auto fun = [&](){
	
};
*/

void solve(){
	int n ;cin >> n;
	int a[n + 1];
	for(int i =1; i <=n ;i++)cin >> a[i];
	int l[n + 1] , r[n + 1];
	stack<int> stp;
	for(int i = 1 ;i <=n ;i++){
		while(stp.empty() == false && a[i] <=a[stp.top()])stp.pop();
		if(stp.empty() == false){
			l[i] = stp.top();
		}
		else l[i] = 0;
		stp.push(i);
	}
	
	while(stp.empty() == false){
		stp.pop();
	}
	for(int i = n ;i >= 1;i--){
		while(stp.empty() == false && a[i] <=a[stp.top()])stp.pop();
		if(stp.empty() == false){
			r[i] = stp.top();
		}
		else r[i] = n + 1;
		stp.push(i);
	}
	
	vector<int> max_value(n + 1);
	for(int i = 1 ;i<=n ;i++){
		int len = max(0 , (i - l[i] - 1)) + max(0 , (r[i] - i - 1)) + 1;
		max_value[len] = max(max_value[len] , a[i]);
	}
	
	int mx = max_value[n];
	for(int i = n ;i >= 1;i--){
		mx = max(mx , max_value[i]);
		max_value[i] = mx;
	}
	
	for(int i =1 ;i<=n ;i++){
		cout << max_value[i] <<" ";
	}
}

int main(){
	
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    // freopen("shakehand.in" , "r" , stdin);
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}