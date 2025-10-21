#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =2e5+11;
const int inf = 1e9;
const ll INF = 1e18;

// product any coprime with n produces integer coprime with n fact.

int sum(int a , int b){
	return (a%MOD + b%MOD)%MOD;
}
int DP[N];
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
   	int tc ; cin >>tc ;
   	for(int i =0 ;i <=8 ;i++)DP[i]=2;
   	DP[9]=3;
   	for(int i =10 ;i<N; i++)DP[i] = sum(DP[i-9] , DP[i-10]) , DP[i]%=MOD;
   	while(tc--){
   		int n ,m ; cin >> n >>m;
   		int Answer =0;
   		while(n){
   			int x = n%10;
   			Answer += (x+m<10?1:DP[m+x-10]);
   			Answer %=MOD;
   			n/=10;
   		}
   		cout <<Answer <<"\n";
   	}
}