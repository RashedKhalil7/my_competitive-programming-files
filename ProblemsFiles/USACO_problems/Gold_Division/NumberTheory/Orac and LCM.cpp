#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int mod = 998244353;
const int N =200005;
const int inf = 1e9;
const ll INF = 1e18;

int MaxDiv[N];
int ans[N][3];
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
	for(int i =2 ;i <N;i++){
		if(MaxDiv[i]==0){
			for(int j  =i ; j<N;j+=i)MaxDiv[j] = i;
		}
	}
	
	int n ; cin >> n;
	for(int i =0 ;i<N;i++)ans[i][0] = ans[i][1] = 100;
	for(int i =0 ;i < n;i++){
		int x ;cin >> x;
		while(x>1){
			int p = MaxDiv[x] , cnt =0;
			while(x%p==0){
				cnt++;
				x/=p;
			}
			if(cnt){
				for(int j = 0 ;j<2 ;j++){
					if(cnt < ans[p][j])swap(cnt, ans[p][j]);
				}
				ans[p][2]++;
			}
		}
	}
	ll res = 1;
	for(int p =2 ; p<N ;p++){
		if(ans[p][2]<=n-2)continue;
		int t = 0;
		if(ans[p][2]==n-1)t = ans[p][0];
		else t = ans[p][1];
		while(t--)res*=p;
	}
	cout << res ;
}