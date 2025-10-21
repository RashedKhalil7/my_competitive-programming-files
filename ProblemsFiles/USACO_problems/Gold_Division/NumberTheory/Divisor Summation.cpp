#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int mod = 998244353;
const int N =1000005;
const int inf = 1e9;
const ll INF = 1e18;


int MaxDiv[N];
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    for(int i = 2 ;i<N; i++){
    	if(MaxDiv[i]==0){
    		for(int j = i ;j<N; j+=i)MaxDiv[j] = i;
    	}
    }
    int n , x,y , DivCount =1;
    cin >> n;
    for(int i =0 ;i  <n ;i++){
		cin >> x;
		y = x;
    	while(x!=1){
    		int prime = MaxDiv[x] , count =0;
    		while(x%prime == 0){
    			x/=prime;
    			count++;
    		}
    		DivCount*=(pow(prime , count+1)-1 )/(prime-1);
    	}
    	cout << DivCount - y<<"\n";
    	DivCount =1;
    }
}