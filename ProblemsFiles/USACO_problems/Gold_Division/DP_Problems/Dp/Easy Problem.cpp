#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =1003;
// product any coprime with n produces integer coprime with n fact.

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // int testCase ; cin >>testCase;	
    // while(testCase--){
   	// }
   	int n ; cin >> n;
   	string s ; cin >> s;
   	vector<ll> a(n);
   	for(int i =0 ;i < n ;i++)cin >> a[i];
   	ll DP[n+1][4];
   	for(int i =0 ;i <=n ;i++)
   		for(int j =0 ;j <4 ;j++)DP[i][j]=1e18;
   		
   	for(int i =0 ;i<4;i++)DP[0][i] =0LL;
   	for(int i =1 ;i<=n ;i++){
   		DP[i][0] = DP[i-1][0] ;
   		DP[i][1] = DP[i-1][1] ;
   		DP[i][2] = DP[i-1][2] ;
   		DP[i][3] = DP[i-1][3] ;
   		if(s[i-1]=='h'){
   			DP[i][0] =DP[i-1][0]+a[i-1];
   		}
   		if(s[i-1]=='a'){
   			DP[i][1] = min(DP[i][0] , DP[i-1][1]+a[i-1]);
   		}
   		if(s[i-1]=='r'){
   			DP[i][2] = min(DP[i][1] , DP[i-1][2]+a[i-1]);
   		}
   		if(s[i-1]=='d'){
   			DP[i][3] = min(DP[i][2] , DP[i-1][3]+a[i-1]);
   		}
   	}
   	cout <<min({DP[n][0],DP[n][1],DP[n][2] ,DP[n][3]});
}