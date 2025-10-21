#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define endl "\n"
const int MOD = 1000000007;
const int N =200002;
// product any coprime with n produces integer coprime with n fact.
// rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1); // rotate right in range [l,r].

ll DP[N][2] , a[N];
int n ;


int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // int testCase ; cin >>testCase;	
	cin >> n;
	for(int i =0 ;i <n ;i++)cin >> a[i];
	DP[0][0] =0 , DP[0][1] = -1e18;
	for(int i =0 ;i<n;i++){
		DP[i+1][0] = max(DP[i][0]+a[i] , DP[i][1]-a[i]);
		DP[i+1][1] = max(DP[i][0]-a[i] , DP[i][1]+a[i]);
	}
	cout <<(DP[n][0]);
}