#include<bits/stdc++.h>
using namespace std;

string s,t;
int last, start, x, ans;
 
void calc(int pos, int u){
	if(u==x){
		if(pos==last)
			++ans;
		return;
	}
	calc(pos+1, u+1);
	calc(pos-1, u+1);
}
int main(){
	#ifndef ONLINE_JUDGE
		freopen("input.in", "r", stdin);
	#endif
	cin>>s>>t;
	for(int i=0; i<s.size(); ++i)
		if(s[i]=='+')
			++last;
		else
			--last;
	for(int i=0; i<t.size(); ++i)
		if(t[i]=='+')
			++start;
		else if(t[i]=='-')
			--start;
		else
			++x;
	calc(start, 0);
	printf("%.9lf\n", (double)ans/(1<<x));
}
