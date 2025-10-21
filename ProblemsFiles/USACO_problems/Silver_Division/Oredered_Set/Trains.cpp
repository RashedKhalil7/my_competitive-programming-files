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
	int n ; cin >> n;
	vector<pair<pair<int ,int > ,int > > train;
	for(int i=0;i<n;i++){
		int l,r ; cin >> l >>r;
		train.push_back({{l,r} , i});
	}
	sort(train.begin() , train.end());
	priority_queue<pair<ll ,int > > pq;
	int idx =1;
	vector<int> ans(n);
	for(auto x: train){
		if(pq.empty()){
			pq.push({(ll)-x.first.second , idx});
			ans[x.second] = idx;
			idx++;
		}
		else{
			auto ele = pq.top();
			if(-ele.first < x.first.first){
				pq.pop();
				pq.push({-x.first.second , ele.second});
				ans[x.second] = ele.second;
			}
			else{
				pq.push({-x.first.second , idx});
				ans[x.second] = idx;
				idx++;
			}
		}
	}
	for(auto x: ans)cout << x <<" ";
	cout <<endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t;cin>>t;
    while(t--)
    	solve();
    return 0;
}
