#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =1003;
// product any coprime with n produces integer coprime with n fact.

int a[N] ,b[N] , c[N] , d[N];
int n , m , c0 , d0;
int DP[N][N];

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // int testCase ; cin >>testCase;	
    // while(testCase--){
   	// }
   	cin >> m >> n >> c0 >> d0;
   	for(int i =1 ;i <= n ;i++){
   		cin >> a[i] >> b[i] >> c[i] >> d[i];
   	}
   	
   	int ans =-1e9;
   	for(int i =1 ;i <=n ;i++){
   		for(int j =0 ;j <=m ;j++){
   			for(int k =0 ; k*c[i] <=j && k*b[i]<=a[i] ;k++){
   				DP[i][j] = max(DP[i][j] , DP[i-1][j-k*c[i]]+k*d[i]);
   			}
   			if(i == n)ans = max(ans , DP[i][j]+(m-j)/c0*d0);
   		}
   	}
   	cout <<ans;
}