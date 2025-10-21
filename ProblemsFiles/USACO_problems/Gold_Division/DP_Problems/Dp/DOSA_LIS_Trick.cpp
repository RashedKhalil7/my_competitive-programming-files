#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =100005;
// product any coprime with n produces integer coprime with n fact.

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // int testCase ; cin >>testCase;	
    // while(testCase--){
   	// }
   	int n ;cin >> n;
   	vector<int> dp;
   	int x ;
   	for(int i =0 ;i <n ;i++){
   		cin >> x;
   		if(x-i>0){
	   		int it = upper_bound(dp.begin() , dp.end() , x-i )-dp.begin();
	   		if(it == sz(dp)){
	   			dp.push_back(x-i);
	   		}
	   		else dp[it] = x-i;
	   	}
   	}
   	cout << n -sz(dp);
   	
}