#include<bits/stdc++.h>

using namespace std;
#define sz(x) int(x.size())

const long long inf = 1e15;
void solve(){
	int n , m;
	cin >> n >>m ;
	vector<long long > C(n);
	for(int i =0 ;i < n;i++)cin >> C[i];
	vector<int> a[n];
	for(int i = 0 ;i<m;i++){
		int k ; cin >> k;
		for(int j =0 ;j <k ;j++){
			int x ; cin >> x;
			x--;
			a[x].push_back(i);
		}
	}
	
	int PW3[n+1];
	PW3[0] = 1;
	for(int i =1 ;i<=n ;i++){
		PW3[i] = PW3[i - 1] * 3;
	}
	
	long long ans = LLONG_MAX;

	for(int msk = 0 ; msk <(PW3[n]) ; msk++){
		vector<int> cnt(m);
		long long sum =0;
		for(int i = 0 ;i <n ;i++){
			int t = (msk/PW3[i])%3;
			for(int _ =0 ; _ < t ;_++){
				for(auto x : a[i])cnt[x]++;
				sum+=C[i];
			}
		}
		
		if(*min_element(cnt.begin() , cnt.end()) >=2)ans = min(ans , sum);
	}
	cout << ans <<"\n";
}
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int tc = 1;
	// cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}