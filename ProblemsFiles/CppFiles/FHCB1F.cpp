#include <bits/stdc++.h>

using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define Rashed_To_Get_Accepted ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
const int N = 100005;
const int MOD = 1e9+7 ;//998244353;
// iota(a.begin() , a.end() , x) , x here means start int

// sort(ord.begin(), ord.end(), [&cnt](int x, int y){
	// return cnt[x] > cnt[y];
// });

// stoi(str) to convert string to int  
// dp?, graph?, bs on answer?, stupid observation?
int dx[] = {1,  -1  ,0 , 0};
int dy[] = {0 , 0 , -1 , 1};


void solve()
{
	int n , k ; cin >> n >>k;
	string s , s1;
	cin >> s >>s1;
	set<char> st;
	vector<int> a;
	for(auto it : s)st.insert(it);
	for(auto it : st)a.push_back(it);
	int n1 = sz(a);
	if(k >=n1){
		cout << (1LL*n*(n+1)/2)<<"\n";
		return;
	}
	ll ans =0;
	for(int msk =0 ; msk <=(1 << n1)-1 ; msk++){
		if(__builtin_popcountll(msk)!=k)continue;
		map<char , int >mp;
		for(int i =0 ;i < n1 ;i++){
			if(msk &(1 << i)){
				mp[a[i]] = 1;
			}
		}
		string s2 = s;
		for(int i=0 ;i < n ; i++){
			if(mp[s[i]] ==1){
				s2[i] = s1[i];
			}
		}
		ll cnt =0 , len =0;
		for(int i =0 ;i < n;i++){
			if(s2[i] == s1[i])len++;
			else{
				cnt+=(len*(len+1)/2);
				len=0;
			}
		}
		cnt +=(len*(len+1)/2);
		ans = max(ans , cnt);
	}
	cout << ans <<"\n";
}

int main(){
	
	Rashed_To_Get_Accepted
	int tc;
	tc = 1;
	cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}