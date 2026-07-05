/*
Well,this is my first time come here
And I have AFOed for three months after NOIP
So,this grade is not bad for me
8+0+5+0+0+4

什么叫离省选结束10分钟纠正样例解释
延长15分钟也就这样吧 
*/
#include<bits/stdc++.h>
using namespace std;
const long long mod1=998244353;
const long long mod2=1000000007;
const long long inf=0x3f3f3f3f3f3f3f3f;
long long id,t;
long long n,m;
vector<long long>e[100011];

void domemset();
void init();
long long read();
void write(long long x);


void fun()
{
	domemset();
	n=read();
	for(int i=1;i<n;i++)
	{
		long long x=read(),y=read();
		e[x].push_back(y);e[y].push_back(x);
	}
	if(id==1)
	{
		long long root;
		for(int i=1;i<=n;i++)
			if(e[i].size()==n-1)
			{
				root=i;break;
			}
		m=read();
		for(int i=1;i<=m;i++)
		{
			long long x=read(),y=read(),op1=read(),op2=read(),r=read();
			if(x==y)
			{
				putchar('1'),putchar('\n');continue;
			}
			else if(x==root||y==root)
			{
				if(r==1)
					write(op1+op2),putchar('\n');
				else
					write((op1+1)*(op2+1)),putchar('\n');
				continue;
			}
			else
			{
				if(op1+op2==0)
					write((r>=3)),putchar('\n');
				else if(op1+op2==1)
					write(min(r,3ll)),putchar('\n');
				else
					if(r==1)
						putchar('3'),putchar('\n');
					else if(r==2)
						putchar('7'),putchar('\n');
					else
						putchar('9'),putchar('\n');
				continue;
			}
		}
	}
	return ;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	srand(time(NULL));
//	init();
	id=read();
//	t=read();
//	for(int i=1;i<=t;i++)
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
