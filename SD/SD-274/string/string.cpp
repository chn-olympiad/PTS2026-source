#include<bits/stdc++.h>
using namespace std;
const int N=205,K=3005,M=205;
int n,k,minn,A[N],B[N],DP[N][M],p[N][M],asd=0;
char C[N],D[K+K+K+K],ans[K+K+K];
int check(int l,int r,int a,int b,char C[])
{
	int len=min(r-l+1,b-a+1);
	for(int i=1;i<=len;i++)
	{
		if(C[l+i-1]<C[a+i-1])
			return 1;
		else if(C[l+i-1]>C[a+i-1])
			return 0;
	}
	return r-l+1<b-a+1?1:0;
}
void DFS(int x,int y,int now)
{
	++asd;
	if(now>k||minn<=y-x+1||asd>=200000000) return ;
	//printf("%d %d %d\n",x,y,now);
	if(now==k)
	{
		minn=y-x+1;
		for(int i=x;i<=y;i++)
			ans[i-x+1]=D[i];
		return ;
	}
	D[x-1]='0';
	int cnt=0;
	for(int i=x-1;i<=y;i++)
		cnt+=check(x-1,i,1+K,n+K,D);
	DFS(x-1,y,now+cnt);
	cnt=0;D[y+1]='0';
	for(int i=x;i<=y+1;i++)
		cnt+=check(i,y+1,1+K,n+K,D);
	DFS(x,y+1,now+cnt);
	cnt=0;
	D[x-1]='1';
	for(int i=x-1;i<=y;i++)
		cnt+=check(x-1,i,1+K,n+K,D);
	DFS(x-1,y,now+cnt);
	
	cnt=0;D[y+1]='1';
	for(int i=x;i<=y+1;i++)
		cnt+=check(i,y+1,1+K,n+K,D);
	DFS(x,y+1,now+cnt);
}
void DFS1(int y,int now)
{
	++asd;
	//printf("%d %d\n",asd,now);
	if(now>k||minn<=y||asd>=809140299) return ;
	if(now==k)
	{
		minn=y;
		for(int i=1;i<=y;i++)
			ans[i]=C[i];
		return ;
	}
	int cnt=0;
	C[y+1]='0';
	for(int i=1;i<=y+1;i++)
		cnt+=check(i,y+1,1,n,C);
	DFS1(y+1,now+cnt);
	C[y+1]='1';
	DFS1(y+1,now);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d%s",&n,&k,C+1);
		int h=0;minn=0x3f3f3f3f;asd=0;
		for(int i=1;i<=n;i++)
			h+=C[i]=='0';
		if(h==n&&n>15)//ȫ0
		{
			if(n*(n+1)/2-1>k)
			{
				printf("Impossible\n");
				continue;
			}
			if(n==1&&C[0]==0)
			{
				printf("Impossible\n");
				continue;
			}
			DFS1(n,n*(n+1)/2-1);
			if(minn==0x3f3f3f3f)
			{
				printf("Impossible\n");
				continue;
			}else
			{
				for(int i=1;i<=minn;i++)
					printf("%c",ans[i]);
				putchar('\n');
			}
			continue; 
		}else
		{
			int cnt=0;
			for(int i=1;i<=n;i++)
				D[i+K]=C[i];
			for(int i=1;i<=n;i++)
				for(int j=i;j<=n;j++)
					cnt+=check(i,j,1,n,C);
			DFS(1+K,n+K,cnt);
			if(minn==0x3f3f3f3f)
			{
				printf("Impossible\n");
				continue;
			}else
			{
				for(int i=1;i<=minn;i++)
					printf("%c",ans[i]);
				putchar('\n');
			}
		}
	}
	return 0;
}
/*
10 10
10 54
0000000000
*/
