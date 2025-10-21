#include<bits/stdc++.h>

using namespace std ;
#define IOS ios_base::sync_with_stdio
#define ll long long 
int cnt=0;
ll n;
 
void dfs(ll t,bool sa,bool go,bool na){
    if(t>n)return;
    if(sa&&go&&na)cnt++;
    dfs(t*10+3,true,go,na);
    dfs(t*10+5,sa,true,na);
    dfs(t*10+7,sa,go,true);
}
void solve(){
    cin>>n;
    dfs(0 , false , false ,false);
    cout<<cnt<<endl;

}
int main(){
	IOS;
	solve();
	// Solve();
	return 0;
}
