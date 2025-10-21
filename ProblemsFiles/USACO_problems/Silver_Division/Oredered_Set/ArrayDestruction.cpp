#include<bits/stdc++.h>
using namespace std;

// ----------Rashed----------
#define ll long long 
#define pb push_back
#define mint map<int, int>
#define sint set<int>
#define mp make_pair
#define F first
#define S second
#define ld long double
#define pii pair<int, int>
#define vi vector<int>
#define vpi vector<pii>
#define me max_element
#define ne min_element
#define ub(v,val) upper_bound(v.begin(),v.end(),val)
#define np(str) next_permutation(str.begin(),str.end())
#define lb(v,val) lower_bound(v.begin(),v.end(),val)
#define sortv(vec) sort(vec.begin(),vec.end())
#define rev(p) reverse(p.begin(),p.end());
#define v vector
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

//----------CONSTANTS----------
const int inf = INT_MAX;
const ld ep = 0.0000001;
const ld pi = acos(-1.0);
const int mod = 1000000007;
const int N = 100005;
//----------GLOBALS----------
// map<int, bool> m;
vector<int> graph[10001];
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
int lcm(int a, int b)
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
//----------- math formlation ---------
//(sx*gy+gx*sy)/(sy+gy));look for it.

//----------SOLUTION----------
/*
const ll INF=3e18;
ll mult(ll a, ll b)
{
	if(a==0||b==0) return 0;
	if(a>INF/b) return INF;
	return a*b;
}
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
*/

void solve(){

}
int arr[2000];
int n;
v<pair<int , int> > vt;
bool ans(int sum){
    vt.clear();
    multiset<int> ms;
    rep(i,0,n){ms.insert(arr[i]);}
    while(!ms.empty()){
        int it = *ms.rbegin();
        ms.erase(ms.find(it));
        if(ms.find(sum - it)==ms.end()){
            return false;
        }
        ms.erase(ms.find(sum-it));
        vt.pb({sum-it, it});
        sum = max(it,sum-it);
    }
    return ms.empty();
}
void Solve()
{
    int t; cin>>t;
    while(t--){
        cin>>n;
        n*=2;
        rep(i,0,n){
            cin>>arr[i];
        }
        sort(arr,arr+n);
        bool ok = 0;
        rep(i,0,n){
            int sum = arr[i]+arr[n-1];
            if(ans(sum)){
                cout<<"YES"<<endl;
                cout<<sum<<endl;
                rep(i,0,vt.size()){
                    cout<<vt[i].first<<" "<<vt[i].second<<endl;
                }
                ok = 1;
                break;
            }
        }
        if(!ok){cout<<"NO"<<endl;}
    }
}

int main(){
	IOS;
	#ifndef ONLINE_JUDGE
		freopen("input.in", "r", stdin);
	#endif
    // freopen("angry.in", "r", stdin);
    // freopen("angry.out","w",stdout);


	// solve();
	Solve();
	return 0;
}
