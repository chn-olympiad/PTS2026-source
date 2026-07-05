#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int c,t;
int n,k;
ll w[210],v[210];
int f[2010][2010],pre[2010][2010][2];
char ss[2010];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d",&n,&k);int p=0;scanf("%s",ss+1);
		memset(f,0,sizeof(f));memset(pre,0,sizeof(pre));
		for(int i=1;i<=k;i++)
		{
			v[i]=i+1;
			for(int j=1;j<=i;j++)
			{
				w[i]+=min(n-1,i-j+1);
			}
			if(w[i]>k) continue;
			p=i;
		}
		memset(f,0x3f,sizeof(f));
		for(int i=n;i<=p;i++) 
		{
			if(w[i]<=k) f[0][w[i]]=v[i];
		}
		for(int i=1;i<=p;i++)
		{
			for(int j=0;j<=k;j++)
			{
				f[i][j]=f[i-1][j];pre[i][j][0]=j;pre[i][j][1]=1;
				if(j>=w[i])
				{
					if(f[i][j-w[i]]+v[i]<f[i][j])
					{
						f[i][j]=f[i][j-w[i]]+v[i];
						pre[i][j][0]=j-w[i];pre[i][j][1]=0;
					}					
				}
			}	
		}
		if(f[p][k]>=1e9) printf("Impossible");
		else
		{
			int u=k,h=p;
			while(1)
			{
				if(pre[h][u][1]==0)
				{
					for(int i=1;i<=h;i++) printf("0");
					printf("1");
					u-=w[h];
				}
				else
				{
					h--;
				}
				if(h==0) break;
			}
			for(int i=1;i<=k;i++)
			{
				if(w[i]==u)
				{
					for(int j=1;j<=i;j++) printf("0");
				}
			 } 
		}
		printf("\n");
	}
	return 0;
}