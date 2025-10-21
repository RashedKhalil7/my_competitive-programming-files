#include<bits/stdc++.h>

using namespace std ;

int main(){
	freopen("square.in", "r", stdin);
	freopen("square.out", "w", stdout);
	int x, y ,x1 ,y1, x2 ,y2 ,x3, y3;
	cin>>x>>y>>x1>>y1>>x2>>y2>>x3>>y3;
	int l , r ,t ,b;
	l = min(x , x2);
	b = min(y , y2);
	r = max(x3 , x1);
	t = max(y1, y3) ;
	int side = max(r - l , t - b);
	cout<<side * side<<endl;
	return 0;
}