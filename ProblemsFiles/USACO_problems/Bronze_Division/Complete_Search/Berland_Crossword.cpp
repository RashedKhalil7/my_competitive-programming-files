#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MOD 1000000007
const int INF = 1e9;
int maxn=200005;
//some note for remebering.
// make sure you tocnt the input in r way.
//sime colon ; is import more than your code hhhh.
void Solve(){
}
 
void solve() {
	int t;cin>>t;
	while(t--){
	int n,u,r,d,l;cin>>u>>r>>d>>l;
	bool ok=0;
	for(int i=0;i<16;i++){
		int ru=u,rr=r,rd=d,rl=l;
		if(i&1){
			rl--;ru--;
		}
		if(i&2){
			rl--;rd--;
		}
		if(i&4){
			rr--;rd--;
		}
		if(i&8){
			rl--;ru--;
		}
		if ((0 <= ru && ru <= n - 2) && (0 <= rr && rr <= n - 2) && (0 <= rd && rd <= n - 2) && (0 <= rl && rl <= n - 2))ok = true;
		}
	cout<<(ok?"YES":"NO")<<endl;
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