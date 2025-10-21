#include <bits/stdc++.h>
 
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define Rashed_To_Get_Accepted ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
const int MOD =1e9+7;  // 1e9+7 ,998244353;
 
// iota(a.begin() , a.end() , x) , x here means start int
 
// sort(ord.begin(), ord.end(), [&cnt](int x, int y){
	// return cnt[x] > cnt[y];
// });
// stoi(str) to convert string to int  
// dp?, graph?, bs on answer?, stupid observation?
 
int dx[] = {1,  -1  ,0 , 0 , -1 , -1 , 1 , 1};
int dy[] = {0 , 0 , -1 , 1 , 1 , -1 , 1 , -1};
 
//Priorities :-
// bitset<int> bts
// complete dp on trees
// binary lifting
// euler tour
// understand dp deque problem 
// bitwise trie
 
const int N = 200005 , LOG = 18;
 
int up[N][LOG+1];
 
 
int jump(int a ,int b){
	for(int i =0 ;i <=LOG ;i++)if(b & (1 << i))a = up[a][i];
	return a ? a :-1;
}
void solve()
{
	int n , q ; cin >> n >> q;
	for(int i =2 ;i <= n;i++){
		int x ; cin >> x;
		up[i][0] = x;
	}
	
	for(int i =1 ;i <= n ;i++){
		for(int j = 1 ;j <= LOG ;j++)up[i][j] = up[up[i][j-1]][j-1];
	}
	
	while(q--){
		int a ,b ; cin >> a>>b;
		cout << jump(a, b) <<"\n";
	}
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