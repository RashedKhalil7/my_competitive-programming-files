#include<bits/stdc++.h>
using namespace std;

int ask(int l , int r){
	if(l>=r)return -1;
	cout <<"? "<<l+1<<" "<<r+1<<"\n";
	int ans;
	cin >> ans;
	return ans-1;
}

int main(){
	int n ; cin >>n;
	int smax = ask(0 , n-1);
	if(smax == 0 || ask(0 , smax)!=smax){
		int l =smax , r = n-1;
		while(r-l>1){
			int mid = (l+r)/2;
			if(ask(smax , mid) == smax){
				r = mid;
			}
			else l = mid;
		}
		cout <<"! "<<r+1<<"\n";
	}
	else{
		int l = 0 , r = smax;
		while(r-l > 1){
			int mid = (l+r)/2;
			if(ask(mid , smax) == smax){
				l = mid;
			}
			else r = mid;
		}
		cout << "! "<<l+1<<"\n";
	}
	return 0;
}