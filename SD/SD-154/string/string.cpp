#include<bits/stdc++.h>
using namespace std;
#define N 310
char str[N];
int n,k;
void Main1()
{
	for(int i=0;i<=32767;i++)
	{
		int I=i;
		
	}
}
void Main2()
{
	int s=(n+2)*(n-1)/2;
	if(s>=k)
	{
		printf("Impossible\n");
		return;
	}
	int zero_[N];
	zero_[0]=0;
	for(int i=1;i<n;i++)
	{
		zero_[i]=zero_[i-1]+i;
	}
	int m=k;
	int ss0=0;
	m-=s;
	int aans=1e9,aannss=0;;
	ss0=n+m/(n-1);
	m=m-(n-1)*(m/(n-1));
	for(int i=0;i<=2;i++)
	{
		int ss=-i+ss0;
		int sss=m+i*(n-1);
		int mm=m+i*(n-1);
		for(int j=n-1;j>=1;j--)
		{
			while(zero_[j]<=mm&&mm>0)
			{
				ss=ss+1+j;
				mm-=zero_[j];
			}
		}
		if(aans>ss)
		{
			aans=ss;
			aannss=i;
		}
	}
	for(int i=1;i<=-aannss+ss0;i++)
	{
		printf("0");
	}
	m=m+aannss*(n-1);
	for(int j=n-1;j>=1;j--)
	{
		while(zero_[j]<=m&&m>0)
		{
			printf("1");
			for(int k=1;k<=j;k++)printf("0");
			m-=zero_[j];
		}
	}
	printf("\n");
}
void Main3()
{
	int s=(n+2)*(n-1)/2;
	if(s>=k)
	{
		printf("Impossible\n");
		return;
	}
	int zero_[N];
	zero_[0]=0;
	for(int i=1;i<n;i++)
	{
		zero_[i]=zero_[i-1]+i;
	}
	int m=k;
	int ss0=0;
	m-=s;
	int aans=1e9,aannss=0;;
	ss0=n+m/(n-1);
	m=m-(n-1)*(m/(n-1));
	for(int i=0;i<=2;i++)
	{
		int ss=-i+ss0;
		int sss=m+i*(n-1);
		int mm=m+i*(n-1);
		for(int j=n-1;j>=1;j--)
		{
			while(zero_[j]<=mm&&mm>0)
			{
				ss=ss+1+j;
				mm-=zero_[j];
			}
		}
		if(aans>ss)
		{
			aans=ss;
			aannss=i;
		}
	}
	for(int i=1;i<=-aannss+ss0;i++)
	{
		printf("0");
	}
	m=m+aannss*(n-1);
	for(int j=n-1;j>=1;j--)
	{
		while(zero_[j]<=m&&m>0)
		{
			printf("1");
			for(int k=1;k<=j;k++)printf("0");
			m-=zero_[j];
		}
	}
	printf("\n");
}
void Main4()
{
	int s=(n+2)*(n-1)/2;
	if(s>=k)
	{
		printf("Impossible\n");
		return;
	}
	int zero_[N];
	zero_[0]=0;
	for(int i=1;i<n;i++)
	{
		zero_[i]=zero_[i-1]+i;
	}
	int m=k;
	int ss0=0;
	m-=s;
	int aans=1e9,aannss=0;;
	ss0=n+m/(n-1);
	m=m-(n-1)*(m/(n-1));
	for(int i=0;i<=2;i++)
	{
		int ss=-i+ss0;
		int sss=m+i*(n-1);
		int mm=m+i*(n-1);
		for(int j=n-1;j>=1;j--)
		{
			while(zero_[j]<=mm&&mm>0)
			{
				ss=ss+1+j;
				mm-=zero_[j];
			}
		}
		if(aans>ss)
		{
			aans=ss;
			aannss=i;
		}
	}
	for(int i=1;i<=-aannss+ss0;i++)
	{
		printf("0");
	}
	m=m+aannss*(n-1);
	for(int j=n-1;j>=1;j--)
	{
		while(zero_[j]<=m&&m>0)
		{
			printf("1");
			for(int k=1;k<=j;k++)printf("0");
			m-=zero_[j];
		}
	}
	printf("\n");
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d",&n,&k);
		scanf("%s",str+1);
		if(c<=3||c>=13)Main1();
		if(c>=4&&c<=6)Main2();
		if(c>=7&&c<=9)Main2();
		if(c>=10&&c<=12)Main2();
	}
	return 0;
}
