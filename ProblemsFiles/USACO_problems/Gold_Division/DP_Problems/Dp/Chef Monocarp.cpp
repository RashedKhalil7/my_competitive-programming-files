#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =5003;
const int inf = 1e9;
// product any coprime with n produces integer coprime with n fact.

int DP[201][401];
int n ;
int T[201];
int matching(int i , int j){
	if(i == n)return 0;
	int &ret =DP[i][j];
	if(ret!=-1)return ret;
	ret = 1e9;
	for(int k = j+1 ; k <=2* n; k++){
		ret = min(ret , matching(i+1 , k)+abs(T[i]-k));
	}
	return ret;
}
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int testCase ; cin >>testCase;	
    while(testCase--){
    	cin >> n;
    	memset(DP , -1 , sizeof DP);
		for(int i =0 ;i < n;i++)cin >> T[i];
		sort(T ,T+n);
		cout <<matching(0 , 0) <<endl;
    }
   
}