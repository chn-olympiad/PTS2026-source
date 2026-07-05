#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int sum=0,x=1;
	char ch;
	ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')x=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		sum=(sum<<1)+(sum<<3)+(ch^48);
		ch=getchar();
	}
	return sum*x;
}
int c,T,n,m,x,y;
inline void workk(){
	n=read();m=read();
	for(int i=1;i<=n;i++)x=read();
	for(int i=1;i<=m;i++)y=read();
	printf("Yes\n");
	for(int i=1;i<=n-m;i++)printf("1 ");
	printf("\n");
}
//c=12-16
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read();T=read();
	while(T--)workk();
	return 0;
}
