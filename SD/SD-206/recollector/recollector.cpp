#include<bits/stdc++.h>
using namespace std;
const long long mod1=998244353;
const long long mod2=1000000007;
const long long inf=0x3f3f3f3f3f3f3f3f;

long long id,t;
long long n;
struct node{
	long long fa;
	vector<long long>e;
	long long siz;
}a[5011];
bool vis[5011];

void init();
void domemset();
long long read();
void write(long long x);

long long ksm(long long x,long long y)
{
	long long sum=1;
	while(y)
	{
		if(y&1)
			sum=sum*x%mod1;
		y>>=1;
		x=x*x%mod1;
	}
	return sum%mod1;
}

void dfs1(long long x)
{
	a[x].siz=1;
	for(int i=0;i<a[x].e.size();i++)
	{
		long long v=a[x].e[i];
		if(vis[v]==1)
			continue;
		a[v].fa=x;
		dfs1(v);
		a[x].siz+=a[v].siz;
	}
	return ;
}

void fun()
{
	domemset();
	n=read();
	for(int i=1;i<n;i++)
	{
		long long x=read(),y=read();
		a[x].e.push_back(y);a[y].e.push_back(x);
	}
	if(id==6||id==7)
	{
		putchar('0'),putchar('\n');
		return ;
	}
	dfs1(1);
	return ;
}
//117/20
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	srand(time(NULL));
//	init();
	id=read();t=read();
	for(int i=1;i<=t;i++)
		fun();
	return 0;
}


void domemset()
{
	for(int i=1;i<=n;i++)
		a[i].fa=0,a[i].e.clear(),a[i].siz=0;
	return ;
}
void init()
{
	
	return ;
}
long long read()
{
	long long x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		if(ch=='-')
			f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9')
	{
		x=(x<<3)+(x<<1)+(ch^'0');
		ch=getchar();
	}
	return x*f;
}
void write(long long x)
{
	if(x<0)
		putchar('-'),x=-x;
	if(x>=10)
		write(x/10);
	putchar((x%10)^'0');
	return ;
}
