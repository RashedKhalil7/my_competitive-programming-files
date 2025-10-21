#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =2005;
const int inf = 1e9;
// product any coprime with n produces integer coprime with n fact.


ll DP[1001][N];
int people[1001] , key[N];
int n , k ;
ll p;
ll expectedAns=0 ;
ll dpMatch(int i , int j){
	if(i==n){
		
		return -1e15;
	}
	if(j>=k)return 1e18;
	ll &ret =DP[i][j];
	if(ret!=-1)return ret;
	ret = 1e18;
	ret =min(ret , dpMatch(i, j+1));
	ll add = abs(key[j] - people[i])+abs(p - key[j]);
	ret = min(ret , max(dpMatch(i+1 , j+1) , add));
	return ret;
}


int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // int testCase ; cin >>testCase;	
    // while(testCase--){}
    cin >> n >> k >> p;
    for(int i =0 ;i <n ;i++)cin >> people[i];
    for(int i =0 ;i <k ;i++)cin >> key[i];
    sort(key , key+k);
    sort(people , people+n);
    memset(DP, -1 , sizeof DP);
	ll ans1 = dpMatch(0 , 0 );
	// dpMatch1(0 , 0);
	
	cout << ans1<<"\n";
   
    
}