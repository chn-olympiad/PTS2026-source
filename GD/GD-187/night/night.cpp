#include<bits/stdc++.h>
using namespace std;
const int N=100009;
list<int> G;
int c,T,n,m,a[N],b[N];
bool bza[30],bzb[30];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		for(int i=0;i<30;i++) 
			bza[i]=bzb[i]=0;
		int s=0;
		for(int i=1;i<=n;i++)
		{
			scanf("%d",&a[i]),s=s^a[i];
			for(int j=0;j<30;j++)
				if(a[i]&(1<<j)) bza[j]=1;
		}
		for(int i=1;i<=m;i++)
		{
			scanf("%d",&b[i]),s=s^b[i];
			for(int j=0;j<30;j++)
				if(b[i]&(1<<j)) bzb[j]=1;
		}
		bool fi=1;
		for(int i=0;i<30;i++)
			if(bza[i]==0&&bzb[i]==1)
				{fi=0;break;}
		if(s!=0||!fi)
		{
			printf("No\n");
			continue;
		}
		if(n==m)
		{
			bool flag=1;
			for(int i=1;i<=n;i++)
				if(a[i]!=b[i])
					{flag=0;break;}
			if(!flag) printf("No\n");
			else printf("Yes\n\n");
			continue;
		}
		if(c<=2)
		{
			bool check=0;
			for(int S=0;S<(1<<(n-m));S++)
			{
				G.clear();
				for(int i=1;i<=n;i++)
					G.push_back(a[i]);
				for(int j=n-m-1;j>=0;j--)
				{
					if(S&(1<<j))
					{
						int u=G.back();
						G.pop_back();
						int v=G.back();
						G.pop_back();
						G.push_front(u^v);
					}
					else
					{
						int u=G.front();
						G.pop_front();
						int v=G.front();
						G.pop_front();
						G.push_back(u^v);
					}
				}
				bool flag=1;
				for(int i=1;i<=m;i++,G.pop_front())
					if(b[i]!=G.front())
						{flag=0;break;}
				if(flag)
				{
					printf("Yes\n");
					for(int j=n-m-1;j>=0;j--)
						printf("%d ",((S&(1<<j))!=0)+1);
					printf("\n"); check=1;break;
				}
			}
			if(!check) printf("No\n");
		}
		else
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
				printf("1 ");
			printf("\n");
		}
	}
	return 0;
}
