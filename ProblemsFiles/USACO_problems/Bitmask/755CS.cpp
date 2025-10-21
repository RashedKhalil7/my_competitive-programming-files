#include<bits/stdc++.h>
using namespace std;

// ----------Rashed----------
#define ll long long 
#define pb push_back
#define v vector
#define xx first
#define yy second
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


//----------GLOBALS----------
// map<int, bool> m;
int dx[8] = {1, 0, -1, 0, 1, 1, -1, -1};
int dy[8] = {0, -1, 0, 1, 1, -1, -1, 1};
vector<int> graph[100001];
bool vis[10001];
//----------SNIPPETS---------
 

/*
struct UnionFind {
    vector<int> r;
    UnionFind(int N) {
        r = vector<int>(N, -1);
    }
    int find(int x) {
        if (r[x] < 0) return x;
        return r[x] = find(r[x]);
    }
    bool unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (r[x] > r[y]) swap(x, y);
        r[x] += r[y];
        r[y] = x;
        return true;
    }
    int size(int x) {
        return -r[find(x)];
    }
};//UnionFind
*/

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

v<int > factorize(int a){
    v<int > ans;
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
 
/*-----Bipartite Graph Test-----*/
int col[10001];
bool checkBipartite(int n, int c)
{

    vis[n] = true;
    col[n] = c;
    for (auto x : graph[n])
    {
        if (!vis[x])
        {
            if (checkBipartite(x, c ^ 1) == false)
                return false;
        }
        else if (col[n] == col[x])
            return false;
    }
    return true;
}
 
/*-----Checking for Palindro
 * me-----*/
bool isPalindrome(string s, int n)
    {
        rep(i, 0, n / 2)
        {
            if (s[i] != s[n - i - 1])
                return false;
        }
        return true;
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

//----------SOLUTION----------

// think in backward way please.....

//----------CONSTANTS----------
const int inf = INT_MAX;
const ld ep = 0.0000001;
const ld pi = acos(-1.0);
const int mod = 1000000007;
const int N = 100005;

void setIO(string s){

    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

struct edge{
    int x ,y;
    bool operator<(const edge &a){
        if(x!=a.x)return x< a.x;
        return y< a.y;
    }
};

// to solve any problem
// you should understand every thing in the problem.
// When you run into a problem you cannot solve,
// it is always effective to consider specific examples.

void solve()
{
    ll n;  cin >>n;
    set<ll> st;
    for(int i=3 ;i<10 ;i++){
        ll a =1;
        for(int x =0 ; x<i ;x++)a*=3;

        for(int x =0 ; x<a ;x++){
            ll t =0 , tmp = x;
            for(int j = 0 ;j<i ; j++){
                t*=10;
                if(tmp%3==0)t+=3;
                else if(tmp%3==1)t+=5;
                else t+=7;
                tmp/=3;
            }
            st.insert(t);
        }
    }
    int ans =0 ;
    for(auto x : st){
        if(x>n)continue;
        map<int , int > mp;
        ll d = x;
        while(d){mp[d%10]++;d/=10;}
        if(mp.size()==3)ans++;
    }
    cout << ans ;
}
    


void Solve(){
    int tc ; cin >> tc;
    while(tc--){
        
    }
}

int main(){
    IOS;
    #ifndef ONLINE_JUDGE
        if (fopen("input.in", "r"))
        {
            freopen("input.in", "r", stdin);
            // freopen("output.txt" , "w" , stdout);
        }
    #endif
    // setIO("citystate");
    // setpr(12);
    solve();
    // Solve();
    return 0;
}