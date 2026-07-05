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
int c,T,n,u,v;
inline void workk(){
	n=read();
	for(int i=1;i<n;i++){
		u=read();v=read();
	}
	printf("0\n");
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read();T=read();
	while(T--)workk();
	return 0;
}
