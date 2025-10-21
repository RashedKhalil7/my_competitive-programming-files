#include <bits/stdc++.h>

using namespace std;

int n,q;
string s;

int main(){
    cin >> n >> s >> q;
    for(int i=0; i<q;i++){
        int m,ma = 0;
        char c;
        cin >> m >> c;
        int l ,r;
        l = r = 0;
        while(l < n && r < n){
            while( r < n){
                if(s[r] != c){
                    if(m == 0) break;
                    m--;
                }
                r++;
            }

            ma = max(ma, r - l );

            m += s[l++] != c;
        }

        cout << ma <<endl;
    }
}
