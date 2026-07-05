#include<bits/stdc++.h>
using namespace std;
char s[210],t[510];
int n,k;
int f1[60][2010],f2[60][2010];
bool f(int len)
{
	bool pd;
	for(int i=0;i<=len-n;i++)
	{
		pd=true;
		for(int j=0;j<n;j++)
			if(s[j]!=t[j+i])
			{
				pd=false;
				break;
			}
		if(pd)return true;
	}
	return false;
}
bool g(int len)
{
	int cnt=0;
	for(int i=0;i<len;i++)
		for(int j=i;j<len;j++)
		{
			bool pd=true;
			for(int k=0;k<min(n,j-i+1);k++)
			{
				if(s[k]>t[k+i])
				{
					cnt++,pd=false;
					break;
				}
				if(s[k]<t[k+i])
				{
					pd=false;
					break;
				}
			}
			if(pd&&(j-i+1<n))cnt++;
			if(cnt>k)return false;
		}
	if(cnt==k)return true;
	return false;
}
void p(int x,int y)
{
	if(!x)
	{
		for(int i=0;i<n;i++)printf("0");
		return;
	}	
	p(x-1,y-f2[x][y]*x);
	for(int i=0;i<f2[x][y];i++)
	{
		if(x==1)printf("0");
		else
		{
			printf("1");
			for(int j=1;j<x;j++)printf("0");
		}
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c<=3)
	{
		while(T--)
		{
			bool pd=false;
			cin>>n>>k;
			cin>>s;
			for(int i=n;i<=15;i++)
			{
				for(int j=0;j<(1<<i);j++)
				{
					for(int k=0;k<i;k++)
						t[k]=((j>>k)&1)+'0';
					if(f(i)&&g(i))
					{
						for(int k=0;k<i;k++)
							cout<<t[k];
						printf("\n");
						pd=true;
						break;
					}
				}
				if(pd)break;
			}
			if(!pd)printf("Impossible\n");
		}
	}
	else if(c<=6)
	{
		while(T--)
		{
			memset(f1,0x3f,sizeof f1);
			f1[0][0]=0;
			cin>>n>>k>>s;
			if(k<n*(n+1)/2-1||n==1)
			{
				printf("Impossible\n");
				continue;
			}
			k-=n*(n+1)/2-1;
			for(int j=0;j<=k;j+=n-1)f1[1][j]=j/(n-1),f2[1][j]=j/(n-1);
			for(int i=2;i<=n;i++)
			{
				f1[i][0]=0;
				int w=i*(i-1)/2;
				for(int j=w;j<=k;j++)
					for(int l=0;l<=j/w;l++)
						if(f1[i][j]>f1[i-1][j-l*w]+l*i)
						{
							f1[i][j]=f1[i-1][j-l*w]+l*i;
							f2[i][j]=l;
						}
			}
			p(n,k);
			printf("\n");
		}
	}
	return 0;
}
