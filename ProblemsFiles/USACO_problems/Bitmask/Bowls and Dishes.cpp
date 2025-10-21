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
	int n , m; cin >> n >>m;
	vector<pair<int ,int > > arr , cond;
	for(int i=0;i<m;i++){
		int x,y ; cin >> x >>y;
		cond.push_back({x,y});
	}
	int k ; cin >> k;
	for(int i=0;i<k;i++){
		int x,y ; cin >> x>>y;
		arr.push_back({x,y});
	}
	int res =0;
	for(int mask =0; mask<(1 <<k) ; mask++){
		map<int ,int > mp;
		int cnt =0;
		for(int i=0;i<k;i++){
			if((1<<i)& mask)mp[arr[i].first]=1;
			else mp[arr[i].second] =1;
		}
		for(auto x: cond){
			if(mp[x.first] && mp[x.second])cnt++;
		}
		if(res<cnt)res = cnt;
	}
	cout << res << endl;
	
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