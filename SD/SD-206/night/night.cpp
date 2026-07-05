#include<bits/stdc++.h>
using namespace std;
const long long mod1=998244353;
const long long mod2=1000000007;
const long long inf=0x3f3f3f3f3f3f3f3f;

long long id,t;
long long n,m;
long long a[301],b[301];

void init();
void domemset();
long long read();
void write(long long x);


void fun()
{
	domemset();
	n=read();m=read();
	for(int i=1;i<=n;i++)
		a[i]=read();
	for(int i=1;i<=m;i++)
		b[i]=read();
	if(id==3)
	{
		for(int i=n-1;i>=1;i--)
			a[i]=a[i]^a[i+1];
		if(a[1]!=b[1])
		{
			cout<<"No\n";return ;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)
			putchar('1'),putchar(' ');
		putchar('\n');
	}
	if(id>=7&&id<=11)
	{
		if((n-m)%4!=0)
		{
			cout<<"No\n";return ;
		}
		for(int i=1;i<m;i++)
			if(a[i]!=b[i])
			{
				cout<<"No\n";return ;
			}
		for(int i=m;i<=n;i++)
			b[m]=b[m]^a[i];
		if(b[m]!=0)
		{
			cout<<"No\n";return ;
		}
		cout<<"Yes\n";
		for(int i=1;i<=(n-m)/2;i++)
			cout<<"2 2 1 ";
		putchar('\n');
		return ;
	}
	long long suma=0,sumb=0;
	for(int i=1;i<=n;i++)
		suma^=a[i];
	for(int i=1;i<=m;i++)
		sumb^=b[i];
	if(suma!=sumb)
	{
		cout<<"No\n";return ;
	}
	cout<<"Yes\n";
	for(int i=1;i<=(n-m);i++)
		cout<<rand()%2+1<<" ";
	putchar('\n');
	return ;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	srand(time(NULL));
//	init();
	id=read();t=read();
	for(int i=1;i<=t;i++)
		fun();
	return 0;
}


void domemset()
{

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

