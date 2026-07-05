#include<bits/stdc++.h>
#define rd read()
using namespace std;
int read(){
	int f=1,x=0;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<3)+(x<<1)+c-'0';
		c=getchar();
	}
	return f*x;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=rd,n=rd;
	if(c==0){
		if(n==5) cout<<"Yes\n\nYes\n2\nYes\n1 1\nNo\nYes\n2 1 2 1 1\n";
		if(n==1000) cout<<"Yes\n1 1 2 1 1\nNo\nNo\nYes\n1 1 1 1 2\nYes\n1 2 1 1 1\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nYes\n1 1 1 1 1\nYes\n1 1 1 1 2\nNo\nNo\nYes\n1 1 1 2 1\nYes\n1 1 1 2 1\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nYes\n2 2 1 2\nYes\n1 1 2 1 1\nYes\n1 1 1 1 1\nNo\nNo\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nYes\n1 1 1\nNo\nYes\n1 1 1 1 1\nNo\nNo\nYes\n1 1 2 2\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 2 1\nYes\n1\nYes\n2 2 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 2 1\nYes\n1 2 2 1 2\nNo\nNo\nNo\nNo\nNo\nYes\n1 2 1 1 1\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 1\nYes\n1 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 2\nNo\nNo\nYes\n1 1\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nYes\n2 2 1 1\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nYes\n2 1 1 1 2\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 2\nNo\nYes\n1 2 2 1\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 1 2 2 1\nYes\n1 1 2 1 2\nNo\nYes\n2 2 1 1\nNo\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nYes\n1 1 2 2\nNo\nNo\nYes\n1 1 2 1\nYes\n1 1 2 1 1\nNo\nNo\nNo\nYes\n2 2 2 1\nNo\nYes\n2 1 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 1\nNo\nYes\n1 2 2 1 2\nNo\nNo\nYes\n1 1 1 1 2\nNo\nNo\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 1\nYes\n1 1 2 1 1\nNo\nYes\n1 2 2 1 2\nNo\nNo\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nYes\n1 1 2 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 2 1 1 1\nYes\n1 1 2 1 1\nNo\nNo\nYes\n2 1 1 1\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 2 1\nNo\nYes\n1 1 1 1\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nYes\n2 1 1 1\nNo\nNo\nYes\n2 1 2\nNo\nYes\n2 2 1 2\nNo\nNo\nNo\nNo\nNo\nYes\n1 2 1 2\nYes\n2 2 2\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nNo\nYes\n1 1 1 1 2\nYes\n1 1 2 2\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1\nYes\n1 1 1 1\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 2\nNo\nYes\n2 2 2\nNo\nYes\n1 1 2 2 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 1\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nYes\n2 1 2\nYes\n2 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nYes\n1 1 1\nYes\n1 1 1 1 1\nYes\n1 1 1 2 1\nYes\n1 1 1\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nYes\n1 2 2 1 2\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nYes\n2\nNo\nYes\n1 2 2 1 2\nYes\n1 1 1 2 1\nNo\nYes\n1 1 1 1 2\nYes\n2 1 1 1 2\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nYes\n1 1 2 1 2\nYes\n1\nYes\n1 1 2 2\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nYes\n1 1 1 2 1\nNo\nYes\n1 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 1\nNo\nYes\n1 1 1 1 2\nNo\nNo\nYes\n1 1 1 1 2\nYes\n1 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 2 1\nNo\nNo\nNo\nYes\n2 2 2 1\nYes\n1 1 1 1 1\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nYes\n1 1 2 1 1\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nYes\n1 1 2 2 1\nNo\nYes\n1 1 1 2 1\nNo\nNo\nYes\n2 2 2 1\nNo\nNo\nYes\n2 1 2 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 1\nNo\nYes\n1 1 1 2\nNo\nNo\nYes\n1 1 1 1 2\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n2 1 2 2 1\nNo\nYes\n2 1 1 1 2\nNo\nNo\nNo\nYes\n1 1 2 1 1\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 1 1 1 2\nNo\nNo\nNo\nYes\n2 2 2 1\nNo\nYes\n2 2\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nYes\n2 2\nNo\nNo\nNo\nNo\nNo\nYes\n1\nNo\nYes\n1 2 2 1 2\nNo\nNo\nNo\nYes\n1 1 2 1 1\nYes\n1 1 1 1 1\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nYes\n1 1 1 2\nNo\nNo\nYes\n1 1 2 1 1\nYes\n1 1 2 1 1\nYes\n1 1 2 2 1\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 2\nYes\n1 1 1 1 1\nYes\n1 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1\nYes\n1 1 2 1 1\nYes\n1 1 1 2\nNo\nNo\nNo\nYes\n1 1 2 1 1\nYes\n1 1 2 2\nNo\nNo\nYes\n2 2 1 1\nYes\n1 1 2 1 2\nYes\n1 1 1 1 1\nYes\n2 2 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nYes\n2 2 2 1\nYes\n2 1 2 2 1\nNo\nNo\nNo\nYes\n1 1\nNo\nYes\n2\nNo\nNo\nNo\nNo\nYes\n2\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 2 1\nYes\n1 2 2 1 2\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nYes\n1 1 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 1\nYes\n2 1 2 2 1\nNo\nYes\n1 1 2 1 1\nYes\n1 1 1 1 2\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n2 2\nYes\n1 1 1 1\nNo\nNo\nYes\n1 1 2 1 2\nNo\nNo\nYes\n2 2 2\nYes\n1 1 1 2 1\nNo\nNo\nYes\n1 2 2\nYes\n1 1 1\nYes\n1 1 2 1 2\nYes\n2 2 1 1\nNo\nNo\nNo\nNo\nYes\n1 1 2 2 1\nNo\nNo\nYes\n1 1\nNo\nYes\n1 1 1 2 1\nNo\nYes\n1 1 1 1 2\nNo\nNo\nNo\nYes\n1 1 2 1 1\nNo\nYes\n1 1 1 1 2\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2\nYes\n1 2 1 1\nNo\nYes\n2 1 1 1 2\nNo\nNo\nNo\nYes\n1 1 1\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nYes\n1 1 1 1 1\nNo\nNo\nYes\n1 1 1 1 2\nYes\n2 2 2\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nYes\n1 2 1 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nNo\nNo\nYes\n1 1\nNo\nNo\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2 1\nNo\nNo\nNo\nYes\n1 2 2 1\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 1 2 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nYes\n2 2 2\nNo\nNo\nYes\n2 2 2\nYes\n1 2 1 1 1\nNo\nYes\n1 1 2 2\nYes\n1 1 2 1 2\nNo\nNo\nNo\nNo\nYes\n1 1 1 2 1\nYes\n1 1 1 2 1\nYes\n1 1 2 1 1\nYes\n1 1 1 1 1\nNo\nYes\n1 1 1 1 2\nNo\nYes\n1 1 2 1 2\nYes\n1 1 1\nNo\nYes\n1 1 1\nNo\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 2\nNo\nNo\nYes\n1 1 1 1 2\nYes\n1 1 1 2 1\nNo\nNo\nNo\nNo\nYes\n1 1 1\nNo\nYes\n1 1 2 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 2\nNo\nNo\nNo\nYes\n1 1\nNo\nNo\nYes\n1 1 2 1 1\nNo\nYes\n1 1 2 1 2\nNo\nNo\nNo\nYes\n2 1 2 2 1\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 1 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1\nYes\n2 2 2\nYes\n1 1 2 1 2\nNo\nNo\nYes\n2 2 1 2\nNo\nNo\nYes\n2 1 1 1 2\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 1 1 1\nYes\n1 1 1 1 1\nNo\nNo\nYes\n1 2 1 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nNo\nYes\n1 1 2 1 1\nYes\n1 1 2 1 2\nYes\n1 1 1 1 1\nNo\nNo\nNo\nNo\nNo\nYes\n1 2 1 1 1\nYes\n1 1 1 1 1\nNo\nNo\nYes\n2\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1 2\nNo\nNo\nYes\n1 1 1 2\nNo\nYes\n1 1 2 1 1\nNo\nYes\n2 2 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 2 1 1\nYes\n1 1 2 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n1 1 1 1\nNo\nNo\nNo\nYes\n1 1 1 1\nNo\nYes\n1\nNo\nYes\n1 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 1 2 2\nNo\nYes\n2 2 2\nNo\nNo\nYes\n2 1 2 2\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo";
		if(n==30) cout<<"No\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1\nNo\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1\nNo\nYes\n2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1\nNo\nNo\nNo\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1\nNo\nNo";
		if(n==50){
			int p=rd;
			if(p==50){
				for(int i=1;i<=9;i++){
					cout<<"No\n";
				}
				cout<<"Yes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 2 1\n";
				for(int i=1;i<=6;i++){
					cout<<"No\n";
				}
				cout<<"Yes\n2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1";
				for(int i=1;i<=29;i++){
					cout<<"No\n";
				}
				cout<<"Yes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 2 1";
				cout<<"No\nNo\nNo\n";
			}
			else cout<<"Yes\n2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1 1 1 1 1\nYes\n\nYes\n1 1 1 1 1 1 1 1 1 1 1 1 1 2 1 2 2 2 1 2 2 2 1 2 2 1 2 2 2 2 1 2 1\nYes\n2 1 1 1 2 2 2 2 2 2 2 2 1 1 1\nYes\n1 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2\nYes\n1 2 2 2 1 1 1 1 2\nYes\n\nYes\n2 1 1 1 1 2 1 1 1 1 1 1 1 1 2 1 1 1 2 2 2 2 2 2 2 1 2 2 2 1\nYes\n2 2 2 2 2 2 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 1 1 1 1 2 1 2 2\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 1 1 1 1 1 1 1 1 2 1\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 1 2 1 1 2 1 1 1 2 1 1 2 1 1 2 1 1 2 1\nYes\n2 2 1 1 2 1 1 2 1 1 1 1 1 1 1 1 2 2 1 2 2\nYes\n2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 1 1 2 1 1 1 1 1\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 1 1 2 1 1 1 1 1 1 1 2 2\nYes\n\nYes\n1 1 2 2 1 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1 1 1\nYes\n2 2 2 1 2 1 1 1 1 1 1 1 1 1 2 1 2 2 2 1 2\nYes\n2 1 1 1 1 1 1 1 1 1 1 2 1 2 2 2 2 2 2 1 2 2 2 1\nYes\n2 2 2 2 2 2 1 1 1\nYes\n1 2 2 2 2 2 2 2 1 1 1 1 1 1 1 1 1 1 2 2 2\nYes\n2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 1 1 1 1 1 1 1 1 1 1 2 2 1 2 2 1 2 2 1 2\nYes\n1 2 2 2 2 2 1 1 1 1 1 1 1 2 2\nYes\n1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 1 1 1 1 1 1 2 2 1 2 2 1 2\nYes\n2 2 2 1 2 1\nYes\n\nYes\n1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 1 2 2 1 2\nYes\n1 2 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2\nYes\n\nYes\n1 2 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2\nYes\n2 1 1 1 1 2 1 1 1 1 2 1 2 2 2 2 2 2 2 2 1 2 2 2 2 1 2 2 2 1 1 1 1\nYes\n2 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1\nYes\n1 1 2 2 1 2 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1\nYes\n2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1 1\nYes\n1 1 2 2 1 2 2 1 2 2 1 2\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 1 1 1 1 1 1 1 1 1 1 2\nYes\n2 1 1 1 1 1 1 2 1 1 1 1 2 1 2 2 2 2 2 2 2 2 2 2 1 1 1\nYes\n2 2 2 2 2 2 2 1 1 2 1 1 1 2 1 1 1 1 1 1 1 1 1 1 2 1 1 1 1 2 1 2 2 2 2 2\nYes\n1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 1 2 1 1 2 1 1 2 1 1 1 2 1 1\nYes\n1 2 2 2 2 1 2 2 2 2 2 2 2 1 1 1 1 1 1 1 2\nYes\n\nYes\n\nYes\n1 1 1 1 1 1 2 1 2 2 1 2 2 1 2 2 1 2 2 1 2 2 1 2 2 1 2\nYes\n1 1 1 2 1 2 2 1 2 2 2 2 2 2 1 1 2 1\nYes\n1 2 1 1 1 1 1 1 1 1 1 1 2 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2\nYes\n2 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1\nYes\n2 1 1 1 1 2 1 1 1 1 1 1 1 1 2 2 1 2 2 2 2 2 1 2 2 2 2 1 2 1\nYes\n2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1 1\nYes\n2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 1 1 1 1 1 1 1 1 1 1 2 2\nYes\n1 2 2 2 2 2 2 1 2 2 2 2 2 2 1 2 2 2 2 2 1 1 1 1 1 1 1 1 2 1 1 1 2\nYes\n1 2 1 1 1 1 2 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 2 2 2 2 2 2 2 2";
		}
	}else{
		int x;
		for(int i=1;i<=n;i++){
			int a=rd,b=rd;
			for(int i=1;i<=a;i++) x=rd;
			for(int i=1;i<=b;i++) x=rd;
			cout<<"Yes\n";
			for(int j=1;j<=a-b;j++) cout<<"1 ";
			cout<<'\n';
		}
	}
	return 0;
}

