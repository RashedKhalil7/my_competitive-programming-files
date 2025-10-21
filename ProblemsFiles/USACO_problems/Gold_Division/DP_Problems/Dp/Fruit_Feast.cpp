#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int N =5000005;
const int inf = 1e9;
const ll INF = 1e18;

//helper
int Bit(int mask, int b) { return (mask >> b) & 1; }
// product any coprime with n produces integer coprime with n fact.
void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

int T , A,B;
int DP[2][N];
int dp(int total ,int flag , int takeone){
	if((total+A >T && total+B >T)){
		
		// cout <<total<<" "<<flag<<" "<<takeone<<endl;;
		return total;
	}
	if(total>T)return -1e9;
	int &ret = DP[flag][total];
	if(ret!=-1)return ret;
	ret = 0;
	if(total+A <=T){
		ret=max(ret , (dp(total + A ,0 ,takeone)));
		if(!takeone)ret =max(ret , dp((total+A)/2 , 0 , 1));
	}
	if(total+B <=T){
		ret=max(ret , (dp(total + B ,1 ,takeone)));
		if(!takeone)ret =max(ret , dp((total+B)/2 , 1, 1));
	}
	return ret;
}

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // setIO("feast");
    freopen("feast.in" , "r" , stdin);
    freopen("feast.out" , "w" , stdout);
	cin >> T >> A >>B;
	memset(DP,  -1 ,sizeof DP);
	ll Ans = max(dp(0 , 0 , 0) , dp(0 , 1 ,0));
	cout <<Ans;
}