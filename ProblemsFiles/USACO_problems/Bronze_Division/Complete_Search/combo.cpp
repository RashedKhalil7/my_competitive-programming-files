#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MOD 1000000007
const int INF = 1e9;
//some note for remebering.
// make sure you tocnt the input in r way.
//sime colon ; is import more than your code hhhh.
void Solve(){

}
 
void solve() {
	int t;cin>>t;
	while(t--){
		int n,m;cin>>n>>m;
		int a[m],ans[26];
		memset(ans,0,sizeof(ans));
		string ss;cin>>ss;
		for(int i=0;i<m;i++){
			cin>>a[i];
		}
		sort(a,a+m);
		for(int i=0;i<n;i++)
		{
			auto low=lower_bound(a,a+m,i+1);
			ans[ss[i]-'a']+=(m-(low-a)+1);
		}
		for(int i=0;i<26;i++){
			cout<<ans[i]<<" ";
		}
		cout<<endl;
	}
}
int main(){
	ios_base::sync_with_stdio(0);   cin.tie(0);  cout.tie(0);
	#ifndef ONLINE_JUDGE
		freopen("input.in", "r", stdin);
	#endif
	//Solve();
	solve();
	return 0;
}