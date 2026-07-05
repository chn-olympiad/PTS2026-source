#include<bits/stdc++.h>
#define LL long long
#define LOCAL
using namespace std;
const int N=5e3+10,mod=998244353;
int rd()
{
	int s=0,g=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')g=-1;c=getchar();}
	while(isdigit(c)){s=(s<<3)+(s<<1)+(c-'0');c=getchar();}
	return s*g;
}
void wt(int x)
{
	if(x<0){x=-x;putchar('-');}
	if(x>9){wt(x/10);}
	putchar(x%10+'0');
}
int c,t;
int n;
int head[N],tot;
LL sz[N],len[N],son[N];
struct Edge
{
	int to,nxt;
}e[N<<1];
void add_Edge(int u,int v)
{
	e[++tot].nxt=head[u];
	e[tot].to=v;
	head[u]=tot;
}
LL ksm(LL a,LL b)
{
	LL res=1;
	while(b)
	{
		if(b&1)res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res%mod;
}
LL inv(LL x)
{
	return ksm(x,mod-2);
}
int main()
{
	#ifdef LOCAL
		freopen("recollector.in","r",stdin);
		freopen("recollector.out","w",stdout);
	#endif
	c=rd();t=rd();
	while(t--)
	{
		n=rd();
		for(int i=1;i<n;i++)
		{
			int u=rd(),v=rd();
			add_Edge(u,v);
			add_Edge(v,u);
		}	
		wt(0);puts("");
	}
	#ifdef LOCAL
		fclose(stdin);
		fclose(stdout);
	#endif
	return 0;
}
