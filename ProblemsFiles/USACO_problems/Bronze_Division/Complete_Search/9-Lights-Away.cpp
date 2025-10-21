#include<bits/stdc++.h>
#include<algorithm>
using namespace std;

bool check(int a,int b,int c){
	int x=min(a,min(b,c));
	int y=max(a,max(b,c));
	int z=a+b+c-x-y;
	return x+z>y;

}
int main(){
	//freopen("input.in","r",stdin);
	int ar[10],mx=0;
	for(int i=0;i<9;i++){
		cin>>ar[i];
	}
	sort(ar,ar+9);
	do{
		int cnt=0;
		for(int i=0;i<3;i++)
		{
			cnt+=check(ar[i*3],ar[i*3+1],ar[i*3+2]);
		mx=max(mx,cnt);
		}
	}
	while(next_permutation(ar,ar+9));

	cout<<mx<<endl;
	return 0;
}
