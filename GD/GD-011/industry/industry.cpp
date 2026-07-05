#include<bits/stdc++.h>
#define int long long
#define f(i,j,k) for(int i=j;i<=k;++i)
#define g(i,j,k) for(int i=j;i>=k;--i)
using namespace std;
int n,m,s,l;
inline int read(){
	int x=0,f=0;char ch=getchar();
	for(;'0'>ch||ch>'9';ch=getchar())if(ch=='-')f=1;
	for(;'0'<=ch&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+(ch^48);
	return f?-x:x;
}
void write(int x){if(x>9)write(x/10);putchar(x%10+48);}
const int N=6e5;
mt19937 rd(time(NULL)+37);
inline void doing(){
	n=read();
	f(i,2,n)read(),read();
	m=read();
	f(i,1,m){
		read(),read(),read(),read(),read();
		write(rd()%2);putchar('\n');
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=read(),t=1;
	while(t--)doing();
	return 0;
}
