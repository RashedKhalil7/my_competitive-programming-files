#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const double eps = 10e-7;
const int mod = 1000000007;
const ll MOD = 998244353;
const int inf = 1e9;
const ll INF = 2e18;
const int N = 200004;

int cbit(int x){
	return __builtin_popcount(x);
}
long long binpow(long long a, long long b , long long MOD) {
    if (b == 0)
        return 1;
    long long res = binpow(a, b / 2 , MOD);
    if (b % 2)
        return res%MOD* res%MOD * a%MOD;
    else
        return res%MOD* res%MOD;
}


// special cases && implementation
// https://codeforces.com/contest/448 T.T.C

int n ;
double a[N] , sec[N];
bool has_left_max = false , has_right_max =false;
double DoBinSearch(double mid){
	double time=0 ;
	for(int  i =0 ;i < n ;i++){
		if(a[i]==mid)continue;
		double cur_time = abs(a[i] - mid)/sec[i];
		if(cur_time > time){
			has_left_max =false;
			has_right_max = false;
			if(mid <a[i]){
				has_right_max = true;
			}
			else has_left_max = true;
			time = cur_time;
		}
		else if(time==cur_time) {
			if(a[i] > mid)has_right_max = true;
			else has_left_max = true;
		}
	}
	return time;
	
}
void solve(){
	cin >> n;
	double mx = 0;
	for(int i =0 ;i  < n; i++){
		cin >> a[i];
		mx = max(mx , a[i]);
	}
	for(int i =0 ;i  < n ;i++)cin >> sec[i];
	double l =0 , r =mx , mid;
	double cur_ans = 1e9 ;
	while(r-l > eps){
		mid = (l+r)/2;
		double new_ans = DoBinSearch(mid);
		cur_ans = min(cur_ans , new_ans);
		if(has_left_max && has_right_max)break;
		if(has_left_max){
			r = mid;
		}
		else l = mid;
	}
	cout <<fixed<< cur_ans <<"\n";
}


void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}


int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
   // setIO("socdist");
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}