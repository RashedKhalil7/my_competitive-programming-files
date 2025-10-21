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

int dx[8] = {0, 1, 0, -1, 1, 1, -1, -1};
int dy[8] = {-1, 0, 1, 0, 1, -1, -1, 1};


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
    long long res = binpow(a, b / 2);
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

// Factorization 

vector<ll> pfactors(ll n) {
    vector<ll> factors;
    for (ll x = 2; x*x <= n; x++) {
        while (n%x == 0) {
            factors.push_back(x);
            n /= x;
        } }
    if (n > 1) factors.push_back(n);
    return factors;
}

string s ,t;
int s1, s2;
int mem[1001][1001];
int solve(int i , int j){
	if(i==s1){
		return s2 - j;
	}
	if(j==s2)return s1 - i;
	if(i==s1 && j==s2)return 0;
	
	int &ret = mem[i][j];
	if(ret!=-1)return ret;
	ret = 1e9;
	ret = min({solve(i+1 , j)+1 , solve(i+1 , j+1)+(s[i]!=t[j]) , solve(i , j+1)+1});
	return ret;
}

void print(int i ,int j , int c , int d){
	if(i==s1 && j==s2)return;
	if(i==s1){
		for(int x = j ; x<s2 ;x++){
			cout <<"INSERT "<<s1+c+1 <<" "<<t[x]<<endl;
			c++;
		}
		return ;
	}
	if(j==s2){
		for(int x = i ; x<s1 ;x++){
			cout <<"DELETE "<<i+1+c<<endl;
		}
		return ;
	}
	int op1 = solve(i+1 , j)+1 , op2 = solve(i+1, j+1)+(s[i]!=t[j]) , op3 = solve(i, j+1)+1;
	int mi = min({op1 ,op2, op3});
	if(mi==op1){
		cout <<"DELETE "<<i+1+c <<endl;
		print(i+1, j , c-1 , d);
		return;
	}
	else if(mi==op2){
		if(s[i]==t[j]){
			print(i+1, j+1 , c , d);
		}
		else{
			cout <<"REPLACE "<<i+1+c-d <<" "<<t[j]<<endl;
			print(i+1, j+1 , c , d);
		}
		return;
	}
	else if(mi==op3){
		cout <<"INSERT "<<i+1+c<<" "<<t[j]<<endl;
		print(i , j+1 , c+1 , d);
		return;
	}
	return;
}
void Process(){
	cin >> s >>t ;
	s1 = sz(s) , s2 = sz(t);
	memset(mem , -1 , sizeof mem);
	cout << solve(0 , 0) <<endl;
	print(0 , 0 , 0 , 0);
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