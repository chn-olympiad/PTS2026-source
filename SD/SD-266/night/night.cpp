#include<bits/stdc++.h>
#define int long long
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
int c,t,a[N],b[N];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(),t=read();
	while(t--){
		int n=read(),m=read();
		for(int i=1;i<=n;i++) a[i]=read();
		for(int i=1;i<=m;i++) b[i]=read();
		if(n==m){
			puts("Yes");
			puts("");
			continue;	
		}
		if((m==1 && !b[1]) || n%3==2) puts("No");
		else{
			puts("Yes");
			for(int i=1;i<=n-m-2;i++) printf("%lld ",i&1?2:1);
			puts("1 1");
		}
	}
	return 0;
}//虽然绚丽多彩，但一闪而过 
