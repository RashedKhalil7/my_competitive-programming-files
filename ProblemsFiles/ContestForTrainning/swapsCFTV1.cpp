#include<bits/stdc++.h>
using namespace std;

// ----------Rashed----------
#define ll long long 
#define pb push_back
#define vt vector
#define ld long double
#define pii pair<int, int>
#define ub(v,val) upper_bound(v.begin(),v.end(),val)
#define np(str) next_permutation(str.begin(),str.end())
#define lb(v,val) lower_bound(v.begin(),v.end(),val)
#define sortv(vec) sort(vec.begin(),vec.end())
#define rev(p) reverse(p.begin(),p.end());
#define remove(s) s.erase(unique(s.begin(),s.end()),s.end());
#define CountofNumber(arr,n,x)  (upper_bound(arr, arr+n, x)-lower_bound(arr, arr+n, x))
#define NumofDigits(n) ((int)log10(n)+1)
#define STN(s) return stoll(s)
#define debug(x) cout << "------> " << x << endl
#define pair_debug(x, y) cout << x << " ------> " << y << endl
#define fre(x, a) for (auto x : a)
#define rep(i, a, b) for (int i = a; i < b; ++i)
#define repe(i, a, b) for (int i = a; i <= b; i++)
#define repl(i, a, b) for (ll i = a; i < b; ++i)
#define repv(i, a, b) for (int i = a; i >= b; i--)
#define IOS ios_base::sync_with_stdio(false)
#define setpr(x) cout << setprecision(x) << fixed
#define clr(i,n) memset(i,n,sizeof(i))
#define endl "\n"
#define print(i,r,f) cout<<(i?r:f)<<endl
#define sz(s) (int)s.size()


int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1};
int dy[8] = {0, -1, 0, 1, 1, -1, -1, 1};

/*-----Sieve of Eratosthenes-----*/
vector<bool> SieveofEratosthenes(int n)
{
    vector<bool> primes(n + 1, true);
    primes[0] = 0;
    primes[1] = 0;
    for (int i = 2; i * i <= n; i++)
    {
        if (primes[i])
        {
            for (int j = i * i; j <= n; j += i)
            {
                primes[j] = false;
            }
        }
    }
 
    return primes;
}
// Factorization 
vector<int > factorize(int a){
    vector<int > ans;
    for(int i = 2 ; i*i<=a ; i++){
        if(a%i)continue;
        while(a%i==0)a/=i;
        ans.pb(i);
    }
    if(a!=1)ans.pb(a);
    return ans;
}
 
/*-----LCM-----*/
ll lcm(ll a, ll b)
{
    return (a / __gcd(a, b)) * b;
}
 
/*
 * don't be lazy in thinking ya 3l2
 * Think twice, code once
 * Think of different approaches to tackle a problem: write them down.
 * Think of different views of the problem. don't look from only one side.
 * don't get stuck in one approach.
 * common mistakes: over_flow
 *                  - out_of_bound index
 *                  -infinite loop
 *                  -corner cases
 *                  -duplication counting.
 */

// Its good to be aware
/*   => int overflow
     => array bounds 
     => special cases (n=1?)
     => do smth instead of nothing 
     => stay organized 
     => WRITE STUFF DOWN DON'T GET STUCK ON ONE APPROACH
     => Read Stuff At Bottom !
     => Be carefully from float numbers into problems like 2.4 maybe it's a bug .
     => make sure you understand every thing from the problem.
     => 2520 its divisible from 1 to 9.
     => when the bound of N is 1e9 think in sqrt(N) solution for itertions.
     => start traning on multiset and priority_queue ./////
     => << this is right shift like 1<<2 = 100 in BR .
     => Train much more on binary search & specially on boolean function.\\\
     => string str ;stringstream ss;  ss << num;  ss >> str;
     => prefix prefix with map.
     => prefix prefix into range problems dif[a]++;dif[b+1]-- .
     => study sorting pair with multipe criteria..
     => swap(value , index).
*/

//----------- math formlation ---------
//(sx*gy+gx*sy)/(sy+gy));look for it.

//----------CONSTANTS----------
const int inf = INT_MAX;
const ld ep = 1.0E-14;
const ld pi = acos(-1.0);
const int mod = 1000000007;
const int N = 100005;
const ll INF = 1e18;

void setIO(string s){

    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

struct edge{
    ll f , s;
};

//UnionFind Data Structure 
struct DSU {
    vector<int> p, sz;
 
    DSU(int N) {
        p.resize(N + 1);
        iota(p.begin(), p.end(), 0);
        sz.resize(N + 1, 1);
    }
 
    int get(int u) {
        return u == p[u] ? u : p[u] = get(p[u]);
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
 
        return true;
    }
};


template<class T> inline bool chmin(T& a, T b){if (a > b) { a = b; return true; } return false;}

//----------SOLUTION----------
// check dp backward .



void solve()
{
    int n; cin >>n;
    multiset<ll > ms;
    ll cnt =0;
    while(n--){
        int x ,y; cin >>x ;
        if(x==1){
            cin >>y;
            ms.insert(y-cnt);
        }
        else if(x==2){
            cin >> y;
            cnt+=y;
        }
        else{
            cout << *ms.begin()+cnt <<endl;
            ms.erase(ms.begin());
        }
    }
}

void Solve(){
    int tc ; cin >> tc;
    while(tc--){
       int n; cin >>n;
       vector<int> prefix(2*n+1) ,suffx(2*n+2);
       for(int i=0;i<n;i++){
            int x; cin >> x ;
            prefix[x] = i;
       }
       for(int i=0;i<n;i++){
            int x ; cin >>x ;
            suffx[x] = i;
       }
       for(int i=3;i<=2*n;i+=2){
            prefix[i] = min(prefx[i] ,prefix[i-2]);
       }
       for(int i=2*n-2;i>2;i-=2){
            suffx[i] = min(suffx[i] , suffx[i+2]);
       }
       ll answer = 2e5;
       for(int i=1;i<2*n;i+=2){
            answer = min(answer ,(ll)prefix[i]+suffx[i+1]);
       }
       cout << answer <<endl;
    }
}


int main(){
    IOS;
    // freopen("help.in" , "r" , stdin);
    #ifndef ONLINE_JUDGE
        freopen("input.in", "r", stdin);
        // freopen("output.txt" , "w" , stdout);
    #endif
    // setIO("citystate");
    // solve();
    Solve();
    return 0;
}