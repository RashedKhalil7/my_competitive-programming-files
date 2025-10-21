#include <bits/stdc++.h>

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
#define sz(x) int(x.size())
#define Rashed_To_Get_Accepted ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
const int MOD =1e9+7;  // 1e9+7 ,998244353;
int cbit(int x){return __builtin_popcountll(x);}

const int MAXN = 400005, LOG = 18;

int NXT[LOG][MAXN] , LEN[LOG][MAXN];

int n ;

void build(){
	
	for(int j = 1 ; j <LOG; j++){
		for(int i =0 ;i <n ;i++){
			
			NXT[j][i] = NXT[j - 1][NXT[j - 1][i]];
			LEN[j][i] = LEN[j - 1][i] + LEN[j - 1][NXT[j - 1][i]];
		}
	}
	
}

ll Find_K_anc(int x , int y){
	
	ll total = 0;
	
	for(int i = 0 ;i<LOG ;i++){
		if((y& (1 << i))){
			total+=LEN[i][x];
			x = NXT[i][x];
		}
	}
	return total;
}


void solve()
{
	ll k;
	cin >> n >> k;
	int a[n];
	for(int i =0 ;i < n;i++)cin >> a[i];
	ll sum = accumulate(a , a+n , 0LL);
	
	if(sum <=k){
		cout <<"1";
		return;
	}
	
	sum = 0;
	
	for(int l =0 , r = 0 ; l < n ; l++){
		while(sum + a[r % n] <=k){
			sum +=a[r % n];
			r++;
		}
		
		NXT[0][l] = r % n;
		LEN[0][l] = r - l;
		sum -=a[l];
	}
	
	build();
	
	// binary search to find the minimum possible subarrays to cover the whole array.
	
	int l =0 , r = n;
	while(l<r){
		int m = (l + r)/2;
		bool ok = false;
		for(int i=0 ;i < n;i++){
			if(Find_K_anc(i , m) >=n)ok = true;
		}
		
		if(ok){
			r = m ;
		}
		else l =m + 1;
	}
	cout <<r ;
	
}
void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

int main(){
	
	Rashed_To_Get_Accepted
	int tc;
	tc = 1;
	// cout << fixed << setprecision(6);
	// cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
	
}	