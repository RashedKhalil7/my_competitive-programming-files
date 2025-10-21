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
const int INF = 1e9;
const int N = 1e5+5;

//Tamplete

int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1};
int dy[8] = {0, -1, 0, 1, 1, -1, -1, 1};

void setIO(string s){

    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

long long binpow(long long a, long long b) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2);
    if (b % 2)
        return res * res * a;
    else
        return res * res;
}

int n ,m;
bool vis[20001];
int bfs(){
	memset(vis , false ,sizeof vis);
	queue<int> q;
	q.push(n);
	int steps =0;
	vis[n] =1;
	while(sz(q)){
		int si = sz(q);
		while(si--){
			int tar = q.front();
			q.pop();
			if(tar==m)return steps;
			if(tar -1>0 && !vis[tar-1]){
				q.push(tar-1);
				vis[tar-1] =1 ;
			}
			if(tar*2 <=20000 && !vis[tar*2]){
				q.push(tar*2);
				vis[tar*2]=1;
			}
		}
		steps++;
	}
	return -1;
}
void solve()
{	
	cin >>n>>m;
	cout << bfs();
	
}

int main(){
	ios_base::sync_with_stdio(false);
	// setIO("closing");
	// int t; cin >>t;
	// while(t--)
		solve();
	return 0;
}