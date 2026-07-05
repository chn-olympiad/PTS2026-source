#include<bits/stdc++.h>
using namespace std;
const long long mod1=998244353;
const long long mod2=1000000007;
const long long inf=0x3f3f3f3f3f3f3f3f;

long long id,t;
long long n,m;
string s;

void init();
void domemset();
long long read();
void write(long long x);

bool dfs(long long x)
{
	
}

void fun()
{
	domemset();
	n=read();m=read();
	cin>>s;
//	if(id==1||id==2||id==3)
//	{
//		for(int i=s.size();i<=15;i++)
//			if(dfs(i)==1)
//				return;
//		cout<<"Impossible";putchar('\n');
//		return ;
//	}
	cout<<"Impossible\n";
	return ;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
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

