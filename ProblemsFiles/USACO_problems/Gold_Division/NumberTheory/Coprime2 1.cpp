#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int mod = 998244353;
const int N =100001;
const int inf = 1e9;
const ll INF = 1e18;

int MaxDiv[N];
int fact[N];
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    for(int i = 2 ;i < N ;i++){
    	if(MaxDiv[i]==0){
    		for(int j =i ;j <N; j+=i)MaxDiv[j] = i;
    	}
    }
    
    int n ,m ;cin >>n  >> m;
    vector<int> a(n);
    for(int i =0 ;i < n;i++){
    	cin >> a[i];
    	int x = a[i];
    	while(x!=1){
    		int p = MaxDiv[x];
    		while(x%p==0){
    			x/=p;
    			fact[p] =1;
    		}
    	}
    }
    vector<int> ans;
    for(int i =1 ;i<=m ;i++){
    	int x = i;
    	bool ok =1;
    	while(x!=1){
    		int p = MaxDiv[x];
    		while(x%p==0){
    			x/=p;
    		}
    		if(fact[p])ok=0;
    	}
    	if(ok)ans.push_back(i);
    }
    cout << sz(ans)<<endl;
    for(auto it : ans)cout <<it <<"\n";
}