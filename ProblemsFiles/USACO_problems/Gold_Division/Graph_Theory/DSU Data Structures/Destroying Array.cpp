#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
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

vector<int > p(N) , s(N,1) ;
vector<ll> sum(N);
ll mx =0;
int find(int x){
	return p[x] = (x==p[x]?x:find(p[x]));
}

void unite(int x,int v){
	x = find(x);
	v = find(v);
	if(v!=x){
		if(s[v]>s[x])
			swap(x,v);
		p[v] = x;
		sum[x]+=sum[v];
		mx = max(mx ,sum[x]);
		s[x]+=s[v];
	}
}

void solve(){
	int n ; cin >> n;
	vector<ll> ans;
	vector<int> mark(n+1);
	for(int i=1;i<=n;i++){
		cin >> sum[i];p[i] = i;
	}
	vector<int> q(n);
	for(int i=n-1;i>=0;i--){
		int x; cin >> x;
		q[i] = x;
	}
	
	for(int i=0;i<n;i++){
		int x = q[i];
		mark[x] =1;
		ans.push_back(mx);
		mx = max(mx, sum[x]);
		if(x-1 && mark[x-1]){
			unite(x,x-1);
		}
		if(x+1 && mark[x+1]){
			unite(x,x+1);
		}
	}
	for(int i=n-1;i>=0;i--)cout << ans[i]<<endl;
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