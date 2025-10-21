#include<bits/stdc++.h>
using namespace std;

char s[10][10];
bool yes(){
	cout<<"YES"<<endl;
	exit(0);
}
void check()
{
	for(int i=1;i<5 ;i++){
		for(int j=1;j<5;j++){
			if(s[i][j]!='x')continue;
			if(s[i+1][j]== 'x' && s[i-1][j]=='x')
				yes();
			if(s[i-1][j-1]=='x' &&s[i+1][j+1]=='x')
				yes();
			if(s[i+1][j-1]=='x' && s[i-1][j+1]=='x')
				yes();
			if(s[i][j+1]=='x' && s[i][j-1]=='x')
				yes();
		}
	}
}
int main(){
	//freopen("input.in","r",stdin);

	for(int i=1;i<5;i++){
		scanf("%s",s[i]+1);
	}
	for(int i=1;i<5;i++){
		for(int j=1;j<5;j++){
			if (s[i][j]=='.')
			{
				s[i][j]='x';
				check();
				s[i][j]='.';
			}
		}

	}
	cout<<"NO"<<endl;
	return 0;
}
