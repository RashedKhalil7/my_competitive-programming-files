#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =100005;
// product any coprime with n produces integer coprime with n fact.

int a[11] ,b[11] , c[11] , d[11];
int weight , ending , c0 , d0;
int DP[1001][11];
int Knapsack(int remainder , int idx){
	if(!remainder)return 0;
	if(idx == ending )return (remainder/c0)*d0;
	int &ret = DP[remainder][idx];
	if(ret!=-1)return ret;
	ret = 0;
	for(int B =0 , C=0 , D=0 ; remainder>=C && B<=a[idx] ;B+=b[idx] ,C+=c[idx] , D+=d[idx]){
		ret = max(ret , Knapsack(remainder - C , idx+1)+D);
	}
	return ret;
	
}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // int testCase ; cin >>testCase;	
    // while(testCase--){
   	// }
   	cin >> weight >> ending >> c0 >> d0;
   	for(int i =0 ;i < ending ;i++){
   		cin >> a[i] >> b[i] >> c[i] >> d[i];
   	}
   	memset(DP , -1 , sizeof DP);
   	cout << Knapsack(weight , 0);
}