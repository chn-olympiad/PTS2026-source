#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define pii pair<int,int>
#define pb push_back
#define debug() cout<<"come here\n"
using namespace std;
int qpow(int a,int b,int p)
{
	int ret=1;
	while(b)
	{
		if(b&1)ret=ret*a%p;
		a=a*a%p;
		b>>=1;
	}
	return ret;
}
int read()
{
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		f=(ch=='-'?-1:f);
		ch=getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
void write(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9)write(x/10);
	putchar('0'+x%10);
}
void writech(int x,char ch)
{
	write(x);
	putchar(ch);
}
int in[100005];
vector<int> dx,dy;
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=read();
	int n=read();
	for(int i=1;i<n;i++)
	{
		int u=read(),v=read();
		in[u]++;
		in[v]++;
	}
	int root=0;
	for(int i=1;i<=n;i++)
	{
		if(in[i]>1)
		{
			root=i;
			break;
		}
	}
	int q=read();
	while(q--)
	{
		int X=read(),Y=read(),op1=read(),op2=read(),r=read();
		dx.clear(),dy.clear();
		if(op1==1)
		{
			if(X==root&&Y==root)dx.pb(root);
			else if(X==root||Y==root)
			{
				dx.pb(Y);
				dx.pb(X);
			}
			else
			{
				dx.pb(X);
				dx.pb(Y);
				dx.pb(root);
			}
		}
		else dx.pb(X);
		if(op2==1)
		{
			if(X==root&&Y==root)dy.pb(root);
			else if(X==root||Y==root)
			{
				dy.pb(Y);
				dy.pb(X);
			}
			else
			{
				dy.pb(X);
				dy.pb(Y);
				dy.pb(root);
			}
		}
		else dy.pb(Y);
		int cnt=0;
		for(auto x:dx)
		{
			for(auto y:dy)
			{
				if(x==root)
				{
					int ans=0;
					if(y==root)ans=1;
					else ans=2;
					cnt+=(ans<=r);
				}
				else
				{
					int ans=0;
					if(y==x)ans=1;
					else if(y==root)ans=2;
					else ans=3;
					cnt+=(ans<=r);
				}
			}
		}
		writech(cnt,'\n');
	}
	return 0;
}

