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

int n;
int modor (string t, int n) {
    int r = 0;
    for (int i = 0; i < (int)t.length(); ++i) {
        r = r * 10 + (t[i] - '0');
        r %= n;
    }
    return r;
}

string sol (int n) {
    queue <string> q;
    set<int> visit;
    string t = "1";
    q.push(t);
    while (!q.empty()) {
        t = q.front(); q.pop();
        int rem = modor(t, n);
        if (rem == 0) return t;
        else if (visit.find(rem) == visit.end()) {
            visit.insert(rem);
            q.push(t + "0");
            q.push(t + "1");
        }    
    }
}
void solve(){
	cin >> n;
	cout << sol(n) <<endl;
	
}
int main(){
	ios_base::sync_with_stdio(false);
	// setIO("closing");
	int t; cin >>t;
	while(t--)
		solve();
	return 0;
}