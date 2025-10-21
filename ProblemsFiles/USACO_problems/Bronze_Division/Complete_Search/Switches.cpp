#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
using namespace std;
typedef tree<int,null_type,less<int>,rb_tree_tag,
tree_order_statistics_node_update> indexed_set;


#define ll long long
#define sz(x) int(x.size())
const ll mod = 1000000007;
const int INF = INT_MAX;
const int N = 1e5+5;
const double eps = -1e8;

//Tamplete

int dx[8] = {-1, 0, 1, 0, 1, 1, -1, -1};
int dy[8] = {0, -1, 0, 1, 1, -1, -1, 1};


void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

// good subarray 
// pbds
// gcc optmization program o3

struct edge{
	string q;
	int v,u;
	// bool operator<(const Edge& y) { return < y.w; }
};


long long binpow(long long a, long long b) {
    if (b == 0)
        return 1;
    long long res = binpow(a%mod, b / 2);
    if (b % 2)
        return res* res * a;
    else
        return res * res;
}

struct DSU {
    vector<ll> p, sz , maxm;
 
    DSU(int N) {
        p.resize(N + 1);
        iota(p.begin(), p.end(), 0);
        sz.resize(N + 1, 1);
        maxm.resize(N+1);
        iota(maxm.begin() , maxm.end() ,0);
    }
 
    int get(int u) {
        return p[u] = (u == p[u] ? u : p[u] = get(p[u]));
    }
    bool unite(int u, int v) {
        u = get(u);
        v = get(v);
 
        if (u == v)
            return false;
 
        if (sz[u] < sz[v])
            swap(u, v);
 
        p[v] = u;
        sz[u] += sz[v];
        maxm[u] = max(maxm[v],maxm[u]);
 
        return true;
    }
};

vector<ll> prime;
void Sieve(int n)
{
    vector<bool> primes(n + 1, true);
    primes[0] = 0;
    primes[1] = 0;
    for (int i = 2; i * i <= n; i++)
    {
        if (primes[i])
        {
        	// prime.push_back(i);
            for (int j = i * i; j <= n; j += i)
            {
                primes[j] = false;
            }
        }
    }
    // return primes;
}


void Process(){
	int n ,m ; cin >> n >> m;
	vector<vector<int> > a(m);
	for(int i =0 ;i < m ;i++){
		int k ; cin >> k;
		for(int j =0 ;j < k ;j++){
			int x; cin >> x;
			x--;
			a[i].push_back(x);
		}
	}
	vector<int> p(m);
	for(int i =0 ;i < m; i++)cin >> p[i];
	int ans =0;
	for(int mask =0 ; mask <(1 <<n) ; mask++){
		int msk =0;
		for(int i=0 ;i <n ;i++){
			if(mask&(1 <<i)){
				msk |=(1 <<i);
			}
		}
		bool ok =1;
		for(int x =0 ;x <m ;x++){
			int cnt =0;
			for(auto it : a[x]){
				if(msk & (1 <<it))cnt++;
				// cout << msk <<" "<<(1<<it) <<" "<<it<<endl;
			}
			// cout << cnt <<endl;;
			if(cnt%2!=p[x])ok=0;
		}
		// cout << endl;
		ans+=ok;
	}
	cout << ans << endl;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // setIO("cardgame");
    // int t ;cin >> t;
    // while(t--)
    Process();    
    return 0;
}