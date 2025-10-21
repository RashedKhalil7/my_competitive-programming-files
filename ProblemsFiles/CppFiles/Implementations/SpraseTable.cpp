#include<bits/stdc++.h>

using namespace std;

#define ll long long
#define getunique(v) {sort(v.begin(), v.end()); v.erase(unique(v.begin(), v.end()), v.end());}

const int MAXN = 200005 , MOD = 1e9 + 7;
int dx[] = {1 , -1 , 1 , -1};
int dy[] = {1 , -1 , -1 , 1};



// sprase table implementation

struct sparse_table {
	vector<vector<int>> sparseTable;
	vector<int> lg;
	sparse_table(vector<int>& v) {
		int n = v.size();
		lg = vector<int>(n + 1);
		for (int i = 2; i <= n; i++) {
			lg[i] = lg[i - 1];
			if ((i & i - 1) == 0)lg[i]++;
		}
		int logN = lg[n];
		sparseTable = vector<vector<int > >(logN + 1);
		sparseTable[0] = v;
		for (int k = 1, len = 1; k <= logN; k++, len <<= 1) {
			sparseTable[k].resize(n);
			for (int i = 0; i + len < n; i++)
				sparseTable[k][i] = min(sparseTable[k - 1][i],
					sparseTable[k - 1][i + len]);
		}
	}
	ll query(int l, int r) {
		int k = lg[r - l + 1];
		return min(sparseTable[k][l], sparseTable[k][r - (1 << k) + 1]);
	}
};



void solve(){
	
}

int main(){
	
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    // init();
	int multitest = 1;
	cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}