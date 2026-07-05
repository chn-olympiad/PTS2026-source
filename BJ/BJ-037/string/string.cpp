#include <bits/stdc++.h>
using namespace std;

const int N=205;
const int K=3005;
const int M=85;

char s[N];
int fail[N];
pair<int,int> nex[N][2];

int findnext(int x,char c)
{
	if(s[x+1]==c)
		return x+1;

	if(!x)
		return 0;

	return findnext(fail[x],c);
}

struct node
{
	int sum, cnt, i;
	bool typ;
} trans[M][K];

pair<int,int> dp[K][M][N][2];
int dep[N], n;
int q[K*M*N*2];

node To_Node(int id)
{
	return (node){id/M/N/2,id/N/2%M,id/2%N,(bool)(id%2)};
}

int To_Id(node x)
{
	return x.sum*M*N*2+x.cnt*N*2+x.i*2+x.typ;
}

void prt(node need)
{
	if(need.sum==0 && need.typ==0 && need.i==0 && need.typ==0)
		return;

	node x=To_Node(q[dp[need.sum][need.cnt][need.i][need.typ].second]);
	prt(x);
	if(x.typ!=need.typ)
	{
		printf("%s",s+1);
		return;
	}

	for(int c=0;c<=1;c++)
	{
		node newx=(node){x.sum, x.cnt+nex[x.i][c].second, nex[x.i][c].first, x.typ};
		newx.sum += dep[newx.i]+newx.cnt;
		if(newx.sum==need.sum && newx.cnt==need.cnt && newx.i==need.i && newx.typ==need.typ)
		{
			printf("%d",c);
			return;
		}
	}
}

void work()
{
	int k;
	scanf("%d %d",&n,&k);
	scanf("%s",s+1);
	fail[0]=fail[1]=0;
	for(int i=2;i<=n;i++)
		fail[i]=findnext(fail[i-1],s[i]);

	for(int i=1;i<=n;i++)
		dep[i]=1+dep[fail[i]];

	for(int i=0;i<=n;i++)
	{
		nex[i][0].first=findnext(i,'0');
		nex[i][1].first=findnext(i,'1');
		nex[i][0].second=dep[i]-dep[nex[i][0].first]+1;
	}
	nex[n][0].second--, dep[n]--;

	int B=sqrt(k*2)+2;
	for(int cnt=0;cnt<=B;cnt++)
		for(int i=0;i<=n;i++)
		{
			node x=(node){0,cnt,i,0};
			for(int j=1;j<=n;j++)
			{
				int c=s[j]-'0';
				node newx=(node){x.sum, x.cnt+nex[x.i][c].second, nex[x.i][c].first, 1};
				newx.sum += dep[newx.i]+newx.cnt;
				x=newx;
			}
			trans[cnt][i]=x;
		}

	int l=1, r=0;
	memset(dp,-1,sizeof(dp));
	dp[0][0][0][0]=make_pair(0,0);
	q[++r]=0;
	while(l<=r)
	{
		node x=To_Node(q[l++]);
		int val=dp[x.sum][x.cnt][x.i][x.typ].first+1;
		for(int c=0;c<=1;c++)
		{
			node newx=(node){x.sum, x.cnt+nex[x.i][c].second, nex[x.i][c].first, x.typ};
			newx.sum += dep[newx.i]+newx.cnt;
			if(newx.sum<=k && dp[newx.sum][newx.cnt][newx.i][newx.typ].first==-1)
			{
				dp[newx.sum][newx.cnt][newx.i][newx.typ]=make_pair(val,l-1);
				if(newx.sum==k && newx.typ==1)
				{
					prt(newx);
					printf("\n");
					return;
				}
				q[++r]=To_Id(newx);
			}
		}

		if(!x.typ)
		{
			node newx=trans[x.cnt][x.i];
			newx.sum += x.sum;
			if(newx.sum<=k && dp[newx.sum][newx.cnt][newx.i][newx.typ].first==-1)
			{
				dp[newx.sum][newx.cnt][newx.i][newx.typ]=make_pair(val,l-1);
				if(newx.sum==k && newx.typ==1)
				{
					prt(newx);
					printf("\n");
					return;
				}
				q[++r]=To_Id(newx);
			}
		}
	}

	printf("Impossible\n");
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin >> c >> T;
	while(T--)
		work();
	return 0;
}