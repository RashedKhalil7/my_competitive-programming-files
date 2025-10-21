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
const int N = 1 << 19;
const ll INF = (1ll << 50);
 
struct node{
	ll sum, leftsum, rightsum, mx;
	void assign(ll value){
		sum = leftsum = rightsum = mx = value;
	}
	void update(ll value){
		sum = leftsum = rightsum = mx = value;
	}
	void combine(node &left, node &right){
		sum = left.sum + right.sum;
		
		leftsum = max(left.leftsum, left.sum + right.leftsum);
		rightsum = max(right.rightsum, right.sum + left.rightsum);
		
		mx = max(left.mx, right.mx);
		mx = max(mx, max(leftsum, rightsum));
		mx = max(mx, sum);
		mx = max(mx, left.rightsum + right.leftsum);
		
		if(mx < -INF) mx = -INF;
		if(sum < -INF) sum = -INF;
		if(leftsum < -INF) leftsum = -INF;
		if(rightsum < -INF) rightsum = -INF;
	}
};
 
ll n, a[N];
node tree[2*N];
 
// [l, r)
void build(int id = 1, int l = 0, int r = n){
	if(l+1 == r){
		tree[id].assign(a[l]);
		return;
	}
	int left = id<<1, right = left+1, mid = (l+r)>>1;
	
	build(left, l, mid); build(right, mid, r);
	
	tree[id].combine(tree[left], tree[right]);
	return;
}
 
// point update -> update(index, value);
void update(int index, ll val, int id = 1, int l = 0, int r = n){
	if(l+1 == r){
		tree[id].update(val);
		return;
	}
	int left = id<<1, right = left+1, mid = (l+r)>>1;
	
	if(index < mid) update(index, val, left, l, mid);
	else update(index, val, right, mid, r);
	
	tree[id].combine(tree[left], tree[right]);
}
 
 
int main(){ 
	cin >> n;
	for(int i = 0; i < n; i++){
		cin >> a[i];
	}
	
	build();
	
	for(int i = 0; i < n; i++){
		int x; cin >> x;
		x--;
		update(x, -INF);
		cout << max(tree[1].mx, 0ll) << '\n';
	}
	
	return 0;
}