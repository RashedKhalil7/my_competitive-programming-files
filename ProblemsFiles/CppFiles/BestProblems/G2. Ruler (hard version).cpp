#include<bits/stdc++.h>

using namespace std;

int query(int a, int b) {
    std::cout << "? " << a << " " << b << std::endl;
    int res;
    std::cin >> res;
    return res;
}

void solve(){
	int lo = 1, hi = 999;
    while (hi - lo > 1) {
        int x = lo + (hi - lo) / 3;
        int y = lo + (hi - lo) * 2 / 3;
        int res = query(x, y);
        if (res == x * y) {
            lo = y;
        } else if (res == x * (y + 1)) {
            lo = x;
            hi = y;
        } else {
            hi = x;
        }
    }
    std::cout << "! " << hi << std::endl;
}
	
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int tc = 1;
	cin >> tc;
	while(tc--){
		solve();
	}
	return 0;
}