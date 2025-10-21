#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MOD = 1e9 + 7;
const int BASE = 31; // A small prime base
vector<ll> prefix_hash, power;

// Precompute hashes and powers
void preprocess(const string &s) {
    int n = s.size();
    prefix_hash.resize(n + 1, 0);
    power.resize(n + 1, 1);

    for (int i = 1; i <= n; i++)
        power[i] = (power[i - 1] * BASE) % MOD;

    for (int i = 0; i < n; i++) {
        prefix_hash[i + 1] = (prefix_hash[i] * BASE + (s[i] - 'a' + 1)) % MOD;
    }
}

// Compute hash of a substring S[l...r]
ll get_hash(int l, int r) {
    ll hash_val = (prefix_hash[r + 1] - prefix_hash[l] * power[r - l + 1] % MOD + MOD) % MOD;
    return hash_val;
}

int main() {
    string s;
    cin >> s;
    preprocess(s);

    int q;
    cin >> q;
    while (q--) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        if (get_hash(l1, r1) == get_hash(l2, r2))
            cout << "Equal\n";
        else
            cout << "Not Equal\n";
    }
    return 0;
}
