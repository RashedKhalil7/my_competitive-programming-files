#include<bits/stdc++.h>

using namespace std;

template <class T> struct Seg {

	int n;

	T ID = 0;

	vector<T> seg;

	T comb(T a, T b) { return a + b; }

	void init(int _n) {

		n = _n;

		seg.assign(n * 2, ID);

	}

	void pull(int p) { seg[p] = comb(seg[p * 2], seg[p * 2 + 1]); }

	void upd(int i, T val) {

		seg[i += n] += val;

		for (i /= 2; i; i /= 2) { pull(i); }

	}

	T query(int l, int r) {

		T ra = ID, rb = ID;

		for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {

			if (l & 1) ra = comb(ra, seg[l++]);

			if (r & 1) rb = comb(rb, seg[--r]);

		}

		return comb(ra, rb);

	}

};


class SGT
{
public:
    int n;
    const int INF = 1e9;
    vector<int > t;
    SGT(int _n)
    {
        n = _n;
        t.resize(4 * n);
    }
 
    int combine(int a ,int b)
    {
        return min(a  ,b);
    }
 
    void update(int v, int tl, int tr, int pos, int new_val)
    {
        if (tl == tr)
        {
            t[v] = new_val;
        }
        else
        {
            int tm = (tl + tr) / 2;
            if (pos <= tm)
                update(v * 2, tl, tm, pos, new_val);
            else
                update(v * 2 + 1, tm + 1, tr, pos, new_val);
            t[v] = combine(t[v * 2], t[v * 2 + 1]);
        }
    }
    int query(int l, int r)
    {
        return query(1, 0, n - 1, l, r);
    }
    void update(int pos, int new_val)
    {
        update(1, 0, n - 1, pos, new_val);
    }
    int query(int v, int tl, int tr, int l, int r)
    {
        if (l > r)
            return INF;
        if (l == tl && r == tr)
        {
            return t[v];
        }
        int tm = (tl + tr) / 2;
        return combine(query(v * 2, tl, tm, l, min(r, tm)), query(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
    }
};

void solve(){
	
	
}


// a is the len of the max diameter;
// the shortest diameter is len(a + 1)/2 

void setIO(string s){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}

int main(){
	
	ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    // setIO("Walk");
    // init();
	int multitest = 1;
	// cin >> multitest;
	while(multitest--){
		solve();
	}
	return 0;
}