#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =1005;
const int inf = 1e9;
const ll INF = 1e18;
// product any coprime with n produces integer coprime with n fact.


ll C[N+1][N+1];
int countDer(int n)
{
  // Base cases
  if (n == 1) return 0;
  if (n == 2) return 1;
 
  // countDer(n) = (n-1)[countDer(n-1) + der(n-2)]
  return (n - 1) * (countDer(n - 1) + countDer(n - 2));
}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int nn , K;
    cin >> nn >> K;
	C[0][0] = 1;
	for (int n = 1; n <= N; n++) {
   		C[n][0] = C[n][n] = 1;
    	for (int k = 1; k <=K; k++){
        	C[n][k] = (C[n - 1][k - 1] + C[n - 1][k])%INF;    
        	C[n][k] %=INF ;
        }
	}
	ll ans =1;
	for(int i =1 ;i <=K ;i++){
		ans = ans + C[nn][i] * countDer(i);
	}
	cout <<ans<<"\n";
}