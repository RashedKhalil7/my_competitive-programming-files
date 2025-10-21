#include <bits/stdc++.h>

using namespace std;

const int N = 2e5+10;
int n, a[N];

bool ok(double m){
	m = 2 * m;
	int cnt = 0, i = 0;
	while(i < n){
		i = upper_bound(a, a+n, ceil(a[i]+m-1)) - a;
		++cnt;
	}
	return cnt <= 3;
}

void print(double m){
	m = 2 * m;
	int cnt = 0, i = 0, j;
	double s;
	while(i < n){
		j = upper_bound(a, a+n, ceil(a[i]+m-1)) - a - 1;
		s = (a[i]+a[j])/2.0;
		printf("%.6lf ", s);
		i = j + 1;
		++cnt;
	}
	while(cnt < 3){
		printf("%.6lf ", s);
		++cnt;
	}
}

int main(){

	scanf("%d", &n);
	for(int i = 0 ; i < n ; ++i) scanf("%d", a+i);
	sort(a, a+n);
	
	double lo = 0, hi = 2e9, mid;
	for(int i = 0 ; i < 100 && hi - lo > 1e-7 ; ++i){
		mid = (hi + lo) / 2;
		if(ok(mid)){
			hi = mid;
		}else{
			lo = mid;
		}
	}
	
	printf("%.6lf\n", hi);
	print(hi);

	return 0;
}
