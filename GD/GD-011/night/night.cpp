#include<bits/stdc++.h>
using namespace std;
#define int long long
#define f(i,j,k) for(int i=j;i<=k;++i)
#define g(i,j,k) for(int i=j;i>=k;--i)
int n,m,s,l;
inline int read(){
	int x=0,f=0;char ch=getchar();
	for(;'0'>ch||ch>'9';ch=getchar())if(ch=='-')f=1;
	for(;'0'<=ch&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+(ch^48);
	return f?-x:x;
}
void write(int x){if(x>9)write(x/10);putchar(x%10+48);}
const int N=300;
inline void doing(){
	n=read();m=read();s=l=0;
	f(i,1,n)s^=read();
	f(i,1,m)l^=read();
	if(s==l)printf("Yes\n\n");
	else printf("No\n");
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--)doing();
}
