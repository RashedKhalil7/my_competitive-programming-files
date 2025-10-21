#include <bits/stdc++.h>
using namespace std;
#define ll long long 
#define sz(x) int(x.size())
#define rotate(l , r) rotate(p.begin() + l, p.begin() + r, p.begin() + r + 1)
#define endl "\n"
const int MOD = 1000000007;
const int mod = 998244353;
const int N =1000005;
const int inf = 1e9;
const ll INF = 1e18;


const int MAX_N = 1e6;

// max_div[i] contains the largest prime that goes into i

int max_div[MAX_N + 1];

int main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    for (int i = 2; i <= MAX_N; i++) {

		if (max_div[i] == 0) {

			for (int j = i; j <= MAX_N; j += i) {

				max_div[j] = i;

			}

		}

	}



 	int n;

	cin >> n;

	for (int i = 0; i < n; i++) {

		int x , a,b;

		cin >> a >> b;
		x = __gcd(a,b);

		int div_num = 1;

		while (x != 1) {

			/*

			 * get the largest prime that can divide x and see

			 * how many times it goes into x (stored in count)

			 */

			int prime = max_div[x];

			int count = 0;

			while (x % prime == 0) {

				count++;

				x /= prime;

			}

			div_num *= count + 1;

		}

		cout << div_num << '\n';

	}
}