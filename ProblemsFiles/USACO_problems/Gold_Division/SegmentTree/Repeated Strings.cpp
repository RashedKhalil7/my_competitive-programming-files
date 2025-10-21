#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const double eps = 10e-7;
const int MOD = 1000000007;
const int mod = 998244353;
const int inf = 1e9;
const ll INF = 2e18;
const int N = 1000005;
 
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
 

pair<int , int> tree[4*N];
int a[4*N];
void build(int pos , int l , int r){
	if(l == r){
		tree[pos].first = a[l];
		tree[pos].second = l;
		return ;
	}
	int mid = (l+r)/2;
	build(pos*2+1 , l , mid);
	build(2*pos+2 , mid+1 , r);
	auto left = tree[2*pos+1] ,right = tree[2*pos+2];
	if(left.first > right.first)tree[pos] = left;
	else if(left.first<right.first)tree[pos] =right;
	else if(left.first == right.first){
		if(left.second<right.second)tree[pos]= left;
		else tree[pos]=right;
	}
	return ;
}

void update(int p , int pos ,int val , int l , int r){
	if(l == r){
		tree[p] = make_pair(val , 1);
		a[l] = val;
		return;
	}
	else{
		int mid = (l+r)/2;
		if(pos <=mid){
			update(2*p+1 , pos , val, l , mid);
		}
		else{
			update(2*p+2 , pos , val , mid+1 , r);
		}
		auto x = tree[2*p+1] , y = tree[2*p+2];
		if(x.first < y.first)tree[p] = x;
		else if(x.first> y.first)tree[p] = y;
		else tree[p] = make_pair(x.first , x.second+y.second);
		return ;
	}
}

pair<int , int > query(int p , int l , int r, int ql , int qr){
	if(l >qr || r <ql)return make_pair(-1 ,0 );
	else if(l>=ql && r<=qr)return tree[p];
	else{
		int mid = (l+r)/2;
		auto left = query(p*2+1 , l , mid , ql , qr);
		auto right =query(2*p+2 , mid+1 ,r , ql , qr);
		if(left.first > right.first)return left;
		else if(left.first<right.first)return right;
		else if(left.first == right.first){
			if(left.second<right.second)return left;
			else return right;
		}
	}
}

void solve(){
	int n , q ;cin >> n >>q;
	vector<string> b(n);
	map<string , int > mp1;
	for(int i =0 ;i < n;i++){
		string s; cin >> s;
		b[i] = s;
		mp1[s] = i;
		map<char , int > mp;
		bool ok =1;
		for(auto c : s)mp[c]++;
		int mi = N;
		for(auto it : mp){
			mi = min(mi , it.second);
		}
		for(auto it : mp){
			if(it.second%mi!=0)ok=0;
		}
		int cnt =mi;
		if(ok==0){
			cnt =0;
			a[i] = cnt;
			continue;
		}
		int id =0;
		for(auto it : mp){
			id+=it.second/mi;
		}
		while(mi%2==0){
			ok =1;
			set<string> st;
			string s1 = "";
			for(int i =0;i <sz(s);i++){
				if(i%id==0){
					if(sz(s1))st.insert(s1);
					s1 = "";
				}
				else s1+=s[i];
			}
			if(sz(st)>1)ok=0;
			if(ok){
				break;
			}
			mi/=2;
			id*=2;
		}
		if(ok)cnt =mi;
		a[i] = cnt;
	}
	while(cbit(n)!=1)n++;
	build(0 , 0 , n-1);
	while(q--){
		string s1 , s2;
		cin >> s1>>s2;
		int l = mp1[s1] , r = mp1[s2];
		if(l>r)swap(l,r);
		cout << b[query(0 , 0 , n-1 ,l , r).second]<<"\n";
	}
	
}
 
void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}
 
int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
   // setIO("moocast");
    int tc =1 ;
    // cin >> tc ;
    while(tc--){
    	solve();
    }
    return 0;	
}