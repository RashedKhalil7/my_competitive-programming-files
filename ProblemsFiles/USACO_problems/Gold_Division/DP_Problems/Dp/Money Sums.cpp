#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =100002;
// product any coprime with n produces integer coprime with n fact.

int DP[N];
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n ; cin >> n;
    vector<int> Coins(n);
    int sum =0;
    for(int i =0 ;i < n;i++)cin >> Coins[i] ,sum+=Coins[i];
    DP[0] =1;
    for(int i =1 ;i<= n;i++){
    	for(int s =sum ; s>=0 ;s--){
    		if(Coins[i-1]+s<=sum){
    			if(DP[s])DP[s+Coins[i-1]]=true;
    		}
    	}
    }
    int ANS =0;
    vector<int>ANSvector;
    for(int i=1 ;i<N ;i++){
    	if(DP[i]){
    		ANS++;
    		ANSvector.push_back(i);
    	}
    }
    cout <<ANS<<endl;
    for(auto it :ANSvector)cout <<it <<" ";
    cout <<endl;
    // int testCase ; cin >>testCase;	
    // while(testCase--){
    	// cin >> s;
    // }
}