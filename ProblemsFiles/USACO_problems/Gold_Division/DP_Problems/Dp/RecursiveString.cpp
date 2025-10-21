#include <bits/stdc++.h>

using namespace std;

long long  dp[40];

string call(int n , int k){
    if(dp[n] < k){
        return "-1";
    }
    if (n == 0) {
        return "a";
    } else if (n == 1) {
        return "b";
    } else if (n == 2) {
        return "c";
    }
    
    for(int i =1 ;i <=3 ;i++){
        if( k > dp[n -i])k-=dp[n-i];
        else {
            return call(n - i ,k);
        }
    }
}
int main() {
    int n , k;
    cin >>n >> k;
    dp[0] =1;
    dp[1] = 1;
    dp[2] = 1;
    for(int i =3; i<= n;i++)dp[i] = dp[i-1]+dp[i-2] + dp[i-3];
    cout << call(n , k);
    return 0;
}