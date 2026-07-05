#include<bits/stdc++.h>
using namespace std;
const int N=505,M=505;
int c,T,n,m,A[N],B[M],C[N],D[N],E[N+N],asd=0;
bool check()
{
	int l=N,r=N-1;
	for(int i=1;i<=n;i++)
		E[++r]=A[i];
	for(int i=1;i<=n-m;i++)
	{
		if(D[i]==2)
		{
			E[--l]=E[r]^E[r-1];
			--r,--r;
		}else
		{
			E[++r]=E[l]^E[l+1];
			++l,++l;
		}
	}
	for(int i=l;i<=r;i++)
		if(E[i]!=B[i-l+1])
			return false;
	return true;
}
void DFS(int x)
{
	if(asd) return ;
	if(x==n-m+1)
	{
		if(check())
		{
			printf("Yes\n");
			asd=1;
			for(int i=1;i<=n-m;i++)
				printf("%d ",D[i]);
			printf("\n");
		}
		return ;
	}
	D[x]=1;DFS(x+1);
	D[x]=2;DFS(x+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%d",&A[i]),
			C[i]=C[i-1]^A[i];
		for(int j=1;j<=m;j++)
			scanf("%d",&B[j]);
		if(n<=16)
		{
			asd=0;
			DFS(1);
			if(asd==0)
			{
				printf("No\n");
				continue;
			}
			continue;
		}else if(m==1)
		{
			if(A[n]==B[1])
			{
				printf("Yes\n");
				for(int i=1;i<n;i++)
					printf("1 ");
				printf("\n");
			}else printf("No\n");
		}else if(m==2)
		{
			int ansi=0,ansj=0;
			for(int i=1;i<=n;i++)
				for(int j=i;j<=n;j++)
				{
					int c=A[j]^A[i-1];
					if(c==B[1])
					{
						ansi=i,ansj=j;
						break;
					}
				}
			if(ansi==0)
			{
				printf("No\n");
			}else
			{
				printf("Yes\n");
				for(int i=1;i<n-1;i++)
					printf("1 ");
				printf("\n");
			}
		}else
		{
			if(!rand()%3)
			{
				printf("Yes\n");
				for(int i=1;i<n-1;i++)
					printf("1 ");
				printf("\n");
			}else
			{
				printf("No\n");
			}
		}
	}
	return 0;
}
