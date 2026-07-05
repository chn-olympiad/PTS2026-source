#include<bits/stdc++.h>
#define int long long
#define R read()
#define gc getchar
using namespace std;
int read()
{
	char c=gc();int x=0,f=1;
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=gc();}
	while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+c-'0',c=gc();
	return x*f;
}
void write(int x,char xx)
{
	if(x<0)putchar('-'),x=-x;
	static int st[35],tot=0;
	do st[++tot]=x%10,x/=10;
	while(x);
	while(tot) putchar(st[tot]+'0'),tot--;
	putchar(xx);
}
#define N 100010
int C,T=1;
int n,u[N],v[N],in[N];
vector<int>g[N];
void solve()
{
	n=R;
	for(int i=1;i<n;i++)u[i]=R,v[i]=R,g[u[i]].push_back(v[i]),g[v[i]].push_back(u[i]),in[u[i]]++,in[v[i]]++;
	if(C==1)
	{
		int x=0;
		for(int i=1;i<=n;++i)if(in[i]==n-1)x=i;
		int Q=R,s,t,ox,oy,r;
		while(Q--)
		{
			s=R,t=R,ox=R,oy=R,r=R;
			if(r>3) r=3;
			if(!ox&&!oy)
			{
				int op;
				if(s==x)
				{
					if(t==x) op=1;
					else op=2;
				}
				else
				{
					if(t==x) op=2;
					else op=3;
				}
				write(op<=r,'\n');
			}
			else if(!ox&&oy)
			{
				if(s==x)
				{
					if(t==x) write(1,'\n');
					else if(r==1) write(1,'\n');
					else write(2,'\n');
				}
				else
				{
					if(t==x)
					{
						if(r==1) write(1,'\n');
						else write(2,'\n');
					}
					else if(s==t) write(1,'\n');
					else write(r,'\n');
				}
			}
			else if(ox&&oy)
			{
				if(s==x)
				{
					if(t==x)write(1,'\n');
					else if(r==1)write(2,'\n');
					else write(4,'\n');
				}
				else if(t==x)
				{
					if(r==1)write(2,'\n');
					else write(4,'\n');
				}
				else if(r==1)write(3,'\n');
				else if(r==2)write(7,'\n');
				else write(9,'\n');
			}
			else if(ox&&!oy)
			{
				if(t==x)
				{
					if(s==x) write(1,'\n');
					else if(r==1)write(1,'\n');
					else write(2,'\n');
				}
				else if(s==x) write(min(2ll,r),'\n');
				else if(s!=t)write(r,'\n');
				else write(1,'\n');
			}
		}
	}
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	C=R;//T=R;
	while(T--)solve();
}
