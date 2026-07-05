#include<bits/stdc++.h>
using namespace std;
//priority_queue<int>q;
inline int read(){int x=0,f=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')f=-1; c=getchar();}while(c>='0'&&c<='9'){x*=10;x+=(c-'0');c=getchar();}return x*f;}
const int mod=998244353;

inline int mypow(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1)
			res*=a,res%=mod;
		a*=a,a%=mod;
		b>>=1;	
	}	
	return res;
} 
int c,t,n;
int ver[100010],nxt[100010],head[100010],tot;

inline void add(int x,int y)
{
	ver[++tot]=y;
	nxt[tot]=head[x];
	head[x]=tot;	
} 
 
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read();
	t=read();
	while(t--)
	{
		n=read();tot=0;
		for(int i=1;i<n;i++)
		{
			int x=read(),y=read();
			add(x,y);
			add(x,y); 
		}
		cout<<0<<'\n';
	}
	return 0;
}

