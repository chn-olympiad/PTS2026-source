#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,b[500100],d[500100],e[100100];
int pi;
bool ji=false;
bool pan(int t)
{
	bool pan=false;
	for(int i=n;i<=t;i++)
	{
		bool ji=true;
		int l=i-n+1,r=i;
		for(int i=l,j=1;i<=r;i++,j++)
			if(d[i]!=b[j])
			{
				ji=false;
				break;
			}
		pan|=ji;
		if(pan)break;
	}
	if(!pan)return false;
	int s=0;
	for(int i=1;i<=t;i++)
		for(int j=i;j<=t;j++)
		{
			bool ji=true;
			for(int k=i,u=1;k<=j;u++,k++)
				if(d[k]<b[u])
				{
					s++;
					ji=false;
					break;
				}
				else
				{
					if(d[k]>b[u])ji=false;
				}
			if(ji)
			{
				if(j-i+1<n)
					s++;
			}
		}
	if(s==k)return true;
	else return false;
}
void shen(int chang)
{
	if(ji)return;
	if(chang>15)return;
	if(pan(chang))
	{
		
		ji=true;
		if(pi>chang)
		{
			for(int i=1;i<=chang;i++)e[i]=d[i];
			pi=chang;
		}
		return;
	}
	d[chang+1]=0;
	shen(chang+1);
	d[chang+1]=-1;
	d[chang+1]=1;
	shen(chang+1);
	d[chang+1]=-1;
}
main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	memset(d,-1,sizeof(d));
	while(t--)
	{
		pi=10000000;
		ji=false;
		memset(b,-1,sizeof(b));
		scanf("%d%d",&n,&k);
		bool pan1=false,pan2=false;
		for(int i=1;i<=n;i++)
		{
			char a;
			cin>>a;
			b[i]=a-'0';
			if(b[i]==1)pan1=true;
			if(b[i]==0)pan2=true;
		}
		if(n==1&&b[1]==0)
		{
			printf("Impossible\n");
			continue;
		}
		shen(0);
		if(!ji)
		{
			if(!pan1)
			{
				if(n*(n+1)/2-1>k)
				{
				printf("Impossible\n");
				continue;
				}
				else
				{
					k=k-n*(n+1)/2+1;
					int q=n-1,u=k/(n-1);
					int v=k-u*(n-1);
					int uv=1000000,qui=0;
					for(int i=0;i<=min(u,n);i++)
					{
						q=n-1;
						int p=v+i*(n-1),s=0;
						while(p)
						{
							if(p>=q*(q+1)/2)
							{
								p-=(q*(q+1)/2);
								s+=1+q;
							}
							else
							q--;
						}
						//cout<<s-qui<<endl;
						if(uv>s-i)
						{
							uv=s-i;
							qui=i;
						}
					}
					for(int i=1;i<=u+n-qui;i++)printf("0");
					v=v+qui*(n-1);
					q=n-1;
					while(v)
					{
						if(v>=q*(q+1)/2)
						{
							v-=(q*(q+1)/2);
							printf("1");
							for(int i=1;i<=q;i++)printf("0");
						}
						else
						q--;
					}
				printf("\n");
				continue;
				}
			}
			else
			{
			printf("Impossible\n");
			continue;
			}
		}
		else
		{
			for(int i=1;i<=pi;i++)	printf("%d",e[i]);
			printf("\n");
			continue;
		}
		
	}
	
}
/*
0 5
7 2000
0000000
*/
