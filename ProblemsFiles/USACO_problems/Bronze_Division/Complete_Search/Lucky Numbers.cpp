#include<bits/stdc++.h>
using namespace std;

// ----------Rashed----------
#define ll long long 
#define pb push_back
#define mint map<int, int>
#define sint set<int>
#define mkp make_pair
#define v vector
#define x first
#define y second
#define ld long double
#define pii pair<int, int>
#define ub(v,val) upper_bound(v.begin(),v.end(),val)
#define np(str) next_permutation(str.begin(),str.end())
#define lb(v,val) lower_bound(v.begin(),v.end(),val)
#define sortv(vec) sort(vec.begin(),vec.end())
#define rev(p) reverse(p.begin(),p.end());
#define debug(x) cout << "------> " << x << endl
#define pair_debug(x, y) cout << x << " ------> " << y << endl
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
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
vector<int> graph[100001];
bool vis[10001];
//----------SNIPPETS---------
 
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
 
/*-----LCM-----*/
int lcm(ll a, ll b)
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
     => prefix sum with map.
     => prefix sum into range problems dif[a]++;dif[b+1]-- .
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
    int need, leave , id;
    bool operator<(const edge &y){
        return need < y.need;
    }
};

int n ; 
v<ll > ans;
void solve()
{
    cin>>n;
    for(int x =2;x<=12;x+=2){
        for(int mask =0;mask<(1<<x);mask++){
            ll cur =0 , fur =0 ,sv =0;
            for(int i =0; i<x;i++){
                if(mask&(1<<i)){
                    cur = cur*10+4;
                    fur++;
                }
                else{
                    cur =cur*10+7;
                    sv++;
                }
            }
            if(sv==fur &&sv){
                ans.pb(cur);
            }
        }
    }
    sort(ans.begin() , ans.end());
    ll prv =0;
    fre(x,ans){
        if(x>=n){
            prv =x;
            break;
        }
    }
    cout<<prv<<endl;

}

void Solve(){
    int tc;cin>>tc;
    while(tc--){
        int n; cin>>n;
        bool ok =0;
        int c1 ,c2,c3;
        for(int i =2;i*i<=n;i++){
            if(n%i==0){
                int t = n/i;
                for(int j = i+1;j*j<=n;j++){
                    if(t/j==i || t/j==j || t/j<=1)continue;
                    if(t%j==0){
                        ok=1;
                        c1=i ;c2=j;c3 = t/j;
                    }
                }
                if(ok)break;
            }
            if(ok)break;
        }
        if(ok){
            cout<<"YES"<<endl;
            cout<<c1<<" "<<c2<<" "<<c3<<endl;
        }
        else{cout<<"NO"<<endl;}
    }
}

int main(){
    IOS;
    #ifndef ONLINE_JUDGE
        freopen("input.in", "r", stdin);
    #endif
    // setIO("citystate");
    solve();
    // Solve();
    return 0;
}