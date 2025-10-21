#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MOD 1000000007
const int INF = 1e9;
const int N = 100005;
//some note for remebering.
// make sure you tocnt the input in r way.
//sime colon ; is import more than your code hhhh.

void Solve() {
	int n;cin>>n;
	vector<ll> ans;
	int ind=0;
	for(int j=1;j<12;j++)
	{
		for(ll mask=0;mask<(1<<j);mask++){
			ind++;
			ll cur=0;
			for(ll i=0;i<j;i++)
			{
				if(mask & (1<<i)){
					cur=cur * 10+7;
				}
				else cur=cur *10+4;
			}
			ans.push_back(cur);
		}
	}
	sort(ans.begin(),ans.end());
	for(int x=0;x<ans.size();x++)
	{
		if(ans[x]==n){
			cout<<x+1<<endl;
			exit(0);
		}
	}
}


void solve() {
	int t;cin>>t;
	while(t--){

	}
}
int main(){
	ios_base::sync_with_stdio(0);   cin.tie(0);  cout.tie(0);
	#ifndef ONLINE_JUDGE
		freopen("input.in", "r", stdin);
	#endif
	Solve();
	//solve();
	return 0;
}