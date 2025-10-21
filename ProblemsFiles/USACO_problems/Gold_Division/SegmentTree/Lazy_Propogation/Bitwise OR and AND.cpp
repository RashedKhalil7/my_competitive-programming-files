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

const int MAXV = 30;

int a[MAXN];
int lazy[4 * MAXN][MAXV] , t[4 * MAXN][MAXV];

// Function to build the segment tree
void build(int v, int tl, int tr)
{
    // If the segment has only one element
    if (tl == tr) {
        // Initialize the tree with the
        // array values
        for (int i = 0; i < MAXV; i++) {

            t[v][i] = ((a[tl] >> i) & 1);
        }
    }
    else {
        // Calculate the middle of the segment
        int tm = (tl + tr) / 2;
        // Recursively build the left child
        build(v * 2, tl, tm);
        // Recursively build the right child
        build(v * 2 + 1, tm + 1, tr);
        // Merge the children values
        for (int i = 0; i < MAXV; i++) {
            t[v][i] = t[v * 2][i] & t[v * 2 + 1][i];
        }
    }
}

// Function to propagate the lazy values to the children
void push(int v, int tl, int tr)
{
    // If the segment has more than one element
    if (tl != tr) {
        for (int i = 0; i < MAXV; i++) {
            // If there is a value to
            // propagate
            if (lazy[v][i]) {
                // Propagate the value
                t[v * 2][i] = t[v * 2 + 1][i]
                    = lazy[v * 2][i] = lazy[v * 2 + 1][i]
                    = 1;
                // Reset the lazy value
                lazy[v][i] = 0;
            }
        }
    }
}

// Function to update a range of the array and the segment
// tree
void update(int v, int tl, int tr, int l, int r, int val)
{
    // Propagate the lazy values before the update
    push(v, tl, tr);
    // If the range is invalid, return
    if (l > r)
        return;
    // If the range matches the segment
    if (l == tl && r == tr) {
        for (int i = 0; i < MAXV; i++) {
            // If the value affects this bit
            if ((val >> i) & 1) {
                // Update the tree and the lazy
                // values
                t[v][i] = lazy[v][i] = 1;
            }
        }
    }
    else {
        // Calculate the middle of the segment
        int tm = (tl + tr) / 2;
        // Recursively update the left child
        update(v * 2, tl, tm, l, min(r, tm), val);
        // Recursively update the right child
        update(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r,
               val);
        for (int i = 0; i < MAXV; i++) {
            // Merge the children values
            t[v][i] = t[v * 2][i] & t[v * 2 + 1][i];
        }
    }
}

// Function to query a range of the array
int query(int v, int tl, int tr, int l, int r)
{
    // Propagate the lazy values before the query
    push(v, tl, tr);
    // If the range is invalid, return the
    // maximum possible value
    if (l > r)
        return (1 << MAXV) - 1;
    // If the range matches the segment
    if (l <= tl && tr <= r) {
        int res = 0;

        for (int i = 0; i < MAXV; i++) {
            // If this bit is set
            if (t[v][i]) {
                // Add it to the result
                res |= (1 << i);
            }
        }
        return res;
    }
    // Calculate the middle of the segment
    int tm = (tl + tr) / 2;
    // Return the AND of the queries on
    // the children
    return query(v * 2, tl, tm, l, min(r, tm))
           & query(v * 2 + 1, tm + 1, tr, max(l, tm + 1),
                   r);
}
void solve(){
	int n , q;
	cin >> n >> q;
	// for(int i=0; i < n; i++)cin >> a[i];
	
	build(1 , 0 , n - 1);
	while(q--){
		int t , l , r , v;
		cin >> t >> l >>r;
		if(t == 1){
			cin >> v;
			update(1, 0, n - 1, l, r - 1, v);
		}
		else{
			cout <<(query(1, 0, n - 1, l, r - 1))<<"\n";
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