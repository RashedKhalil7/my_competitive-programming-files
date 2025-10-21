#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =300005;
const int inf = 1e9;
// product any coprime with n produces integer coprime with n fact.

int n , a[101] ,b[101];
int DP[101][10001];
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int testCase ; cin >>testCase;	
    while(testCase--){
    	int n ; cin >> n;
    	string s[2];
    	cin >> s[0] >> s[1];
    	for(int i =0 ;i <2 ;i++){
    		while(s[0].back()=='.' && s[1].back()=='.'){
    			s[0].pop_back();
    			s[1].pop_back();
    		}
    		reverse(s[0].begin() ,s[0].end());
    		reverse(s[1].begin() , s[1].end());
    	}
    	n = sz(s[0]);
    	int cost[n][2];
    	memset(cost , 0 , sizeof cost);
    	for(int i =0 ; i<n ;i++){
    		for(int j =0 ;j <2 ;j++)cost[i][j] =(s[j][i]=='*');
    	}
    	vector<vector<int> > DP(n , vector<int> (2, inf));
    	
    	DP[0][0] = cost[0][1];
    	DP[0][1] = cost[0][0];
    	for(int i =1 ;i < n ;i++){
    		DP[i][0] = min(DP[i][0] , DP[i-1][0]+1+cost[i][1]);
    		DP[i][1] = min(DP[i][1] , DP[i-1][1]+1+cost[i][0]);
    		DP[i][0] = min(DP[i][0] , DP[i-1][1]+2);
    		DP[i][1] = min(DP[i][1] , DP[i-1][0]+2);
    	}
    	
    	cout <<min(DP[n-1][0] , DP[n-1][1])<<"\n";
    }
   
    
}