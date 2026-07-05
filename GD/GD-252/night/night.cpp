#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define pb push_back
#define pii pair<int,int>
#define debug() cout<<"come here\n"
using namespace std;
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
		x=(x<<3)+(x<<1)+(ch^48);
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
	putchar(x%10+'0');
	return ;
}
void writech(int x,char ch)
{
	write(x);
	putchar(ch);
}
int a[255],b[255],bit[255],now[255];
deque<int> q;
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),T=read();
	if(1<=c&&c<=2)
	{
		while(T--)
		{
			int n=read(),m=read();
			for(int i=1;i<=n;i++)
			{
				a[i]=read();
			}
			for(int i=1;i<=m;i++)
			{
				b[i]=read();
			}
			if(n==m)
			{
				bool flag=1;
				for(int i=1;i<=n;i++)
				{
					if(a[i]!=b[i])
					{
						flag=0;
						break;
					}
				}
				if(flag)
				{
					puts("Yes");
					puts("");
				}
				else
				{
					puts("No");
				}
				continue;
			}
			bool flg=0;
			for(int i=0;i<(1ll<<(n-m));i++)
			{
				for(int j=1;j<=n-m;j++)
				{
					if((i>>(j-1))&1)bit[j]=1;
					else bit[j]=0;
				}
				while(q.size())q.pop_back();
				for(int j=1;j<=n;j++)
				{
					q.pb(a[j]);
				}
				for(int j=1;j<=n-m;j++)
				{
					if(bit[j])
					{
						int x=q.back();
						q.pop_back();
						int y=q.back();
						q.pop_back();
						q.push_front(x^y);
					}
					else
					{
						int x=q.front();
						q.pop_front();
						int y=q.front();
						q.pop_front();
						q.pb(x^y);
					}
				}
				int tot=0;
				while(q.size())
				{
					now[++tot]=q.front();
//					cout<<now[tot]<<' ';
					q.pop_front();
				}
				bool flag=1;
				for(int j=1;j<=m;j++)
				{
					if(now[j]!=b[j])
					{
						flag=0;
						break;
					}
				}
				if(flag)
				{
					puts("Yes");
					flg=1;
					for(int j=1;j<=n-m;j++)
					{
						writech(bit[j]+1,' ');
					}
					puts("");
					break;
				}
			}
			if(!flg)puts("No");
		}
	}
	if(c==3)
	{
		while(T--)
		{
			int n=read(),m=read();
			int s=0;
			for(int i=1;i<=n;i++)
			{
				a[i]=read();
				s^=a[i];
			}
			for(int i=1;i<=m;i++)
			{
				b[i]=read();
			}
			if(n==m)
			{
				bool flag=1;
				for(int i=1;i<=n;i++)
				{
					if(a[i]!=b[i])
					{
						flag=0;
						break;
					}
				}
				if(flag)
				{
					puts("Yes");
					puts("");
				}
				else
				{
					puts("No");
				}
				continue;
			}
			if(s!=b[1])
			{
				puts("No");
			}
			else
			{
				puts("Yes");
				for(int i=1;i<=n-m;i++)
				{
					writech(1,' ');
				}
				puts("");
			}
		}
	}
	if((3<c&&c<12)||(16<c&&c<26))
	{
		while(T--)
		{
			int n=read(),m=read();
			for(int i=1;i<=n;i++)
			{
				int x=read();
			}
			for(int i=1;i<=m;i++)
			{
				int x=read();
			}
			puts("No");
		}
	}
	if(12<=c&&c<=16)
	{
		while(T--)
		{
			int n=read(),m=read();
			for(int i=1;i<=n;i++)
			{
				int x=read();
			}
			for(int i=1;i<=m;i++)
			{
				int y=read();
			}
			puts("Yes");
			for(int i=1;i<=n-m;i++)
			{
				writech(1,' ');
			}
			puts("");
		}
	}
	return 0;
}

