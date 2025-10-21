#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
#define ll long long 
typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;


#define ll long long
#define sz(x) int(x.size())
#define mod 1000000007
const int INF = INT_MAX;
const int N = 1e5+5;
const double eps = -1e8;

//Tamplete

int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1};
int dy[8] = {0, -1, 0, 1, 1, -1, -1, 1};



void setIO(string s){

    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

// good subarray 
// pbds
// gcc optmization program o3

struct edge{
	int f,s,i;
	// bool operator<(const Edge& y) { return < y.w; }
};


void solve(){
	int n ,m;
	cin >>n >>m;
	int dp[n+1][n+1];
	memset(dp, 0 ,sizeof dp);
	for(int i=0;i<m;i++){
		int x,y ; cin >> x >> y;
		dp[x][y]=1;
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			dp[i][j]+=dp[i][j-1]+dp[i-1][j] - dp[i-1][j-1];
		}
	}
	
	int ans1 ,ans2,ans3,ans4,cnt=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			ans1= dp[i][j];
			ans2 = dp[i][n] - ans1;
			ans3 = dp[n][j]-ans1;
			ans4 = dp[n][n] - ans2 - ans3 -ans1;
			cnt = max(cnt ,min({ans1,ans2,ans3,ans4}));
			
		}
	}
	cout << cnt <<endl;

}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // int t;cin>>t;
    // while(t--)
    	solve();
    return 0;
}
