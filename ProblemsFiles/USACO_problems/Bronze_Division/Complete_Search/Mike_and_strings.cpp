#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MOD 1000000007
const int INF = 1e9;
const int N = 100005;
//some note for remebering.
// make sure you tocnt the input in r way.
//sime colon ; is import more than your code hhhh.
//  Mike and strings


void solve()
{
	int t;cin>>t;
	vector<string> v(t);
	for(int i=0;i<t;i++)
	{
		cin>>v[i];
	}
	int cnt=INF,r=INF;
	for(int i=0;i<t;i++)
	{
		int ans=0;
		int k;
		for(int j=0;j<t;j++)
		{
			string ss = v[j];
			string s = v[i];
			int k = s.length();
			while(s!=ss&&k>-5)
			{
				ss.push_back(ss[0]);
				ss.erase(ss.begin());
				ans++;
				k--;
				r = min(r,k);
			}
		}
		//cout<<r<<endl;
		if(r>=0)r=INF;
		else r=-1;
		cnt = min(cnt ,min(ans,r));
	}
	cout<<(cnt>=0?cnt:-1)<<endl;

}


int main(){
	ios_base::sync_with_stdio(0);   cin.tie(0);  cout.tie(0);
	#ifndef ONLINE_JUDGE
		freopen("input.in", "r", stdin);
		// freopen("lepus.out","w",stdout);
	#endif
	solve();
	return 0;
}