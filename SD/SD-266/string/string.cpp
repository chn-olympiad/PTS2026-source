#include<bits/stdc++.h>
using namespace std;
const int N=1018;
inline int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0' || c>'9'){
		if(c=='-')
			f=-1;
		c=getchar();
	}
	while(c>='0' && c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
int c,T,n,k;
char ch[N];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read(),T=read();
	while(T--){
		n=read(),k=read();
		scanf("%s",ch+1);
		if(n==1){
			if(ch[1]=='1') puts("1");
			else puts("Impossible");
			continue;
		}
		int k1=n*(n+1)/2-1;
		int res=k-k1;
		if(res%(n-1)==0){
			for(int i=1;i<=res/(n-1);i++) printf("0");
			for(int i=1;i<=n;i++) printf("%c",ch[i]);
			puts("");	
		}
		else puts("Impossible");
	}
	return 0;
}//终将变成一道彩虹 

