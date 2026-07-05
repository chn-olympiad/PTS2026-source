#include<bits/stdc++.h>
using namespace std;
#define int long long

inline int read()
{
	int x=0,r=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') r=-1;
		ch=getchar();
	}
	while(isdigit(ch))
	{
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*r;
}

inline string read1()
{
	string re="";
	char ch=getchar();
	while(!isdigit(ch))
	{
		ch=getchar();
	}
	while(isdigit(ch))
	{
		re+=ch;
		ch=getchar();
	}
	return re;
}

const int mo=998244353;

int NUM;
int n,m;
int a[255],b[255];
deque<int> p,l,o;

void work1()
{
	while(p.size()) p.pop_front();
	while(l.size()) l.pop_front();
	while(o.size()) o.pop_front();
	for(int i=1;i<=n;i++) l.push_back(a[i]);
	for(int i=1;i<=m;i++) o.push_back(b[i]);
	for(int i=0;i<(1<<(n-m));i++)
	{
		p=l;
		for(int j=0;j<n-m;j++)
		{
			if(i>>j&1)
			{
				int u1=p.back();
				p.pop_back();
				int u2=p.back();
				p.pop_back();
				p.push_front(u1^u2);
			}
			else
			{
				int u1=p.front();
				p.pop_front();
				int u2=p.front();
				p.pop_front();
				p.push_back(u1^u2);
			}
		}
		if(p==o)
		{
			cout<<"Yes\n";
			for(int j=0;j<n-m;j++)
			{
				if(i>>j&1)
				{
					printf("2 ");
				}
				else
				{
					printf("1 ");
				}
			}
			printf("\n");
			return;
		}
	}
	printf("No\n");
}

void work2()
{
	int u=0;
	for(int i=1;i<=n;i++) u^=a[i];
	if(u==b[1])
	{
		printf("Yes\n");
		for(int i=1;i<n;i++)
		{
			printf("1 ");
		}
		printf("\n");
	}
	else
	{
		printf("No\n");
	}
}

void work3()
{
	int nw=4;
	int re=4;
	if(m==3)
	{
		int re=0;
		for(int i=4;i<=n;i++)
		{
			re^=a[i];
		}
		if(re==0)
		{
			printf("Yes\n");
			for(int i=4;i<=n;i++)
			{
				if(i%3==0) printf("1 ");
				else printf("2 ");
			}
			printf("\n");
		}
		else
		{
			printf("No\n");
		}
		return;
	}
	while(nw<=m)
	{
		int op=0;
		int hl=0;
		int fl=0;
		int i;
		for(i=re;i<=n;i++)
		{
			hl^=a[i];
			op++;
			if(hl==b[nw]&&op%3==1&&(nw!=m||i==n))
			{
				fl=1;
				break;
			}
		}
		if(!fl)
		{
			printf("No\n");
			return;
		}
		for(int j=op/3;j>=1;j--)
		{
			o.push_front(1);
			o.push_front(2);
			o.push_front(2);
		}
		nw=i+1;
	}
	printf("Yes\n");
	while(o.size())
	{
		printf("%lld ",o.front());
		o.pop_front();
	}
	printf("\n");
}

void work()
{
	n=read();
	m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	if(NUM<=2) work1();
	else if(NUM==3) work2();
	else if(NUM>=7) work3();
}

signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	NUM=read();
	int T=1;
	T=read();
	while(T--) work();
}
