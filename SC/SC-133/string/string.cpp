#include<bits/stdc++.h>
using namespace std;
int cd=0;
const int N=205,A=3005;
int a[N],s[N],b[N];
int dp[A][2],fq[A][2];
int n,k;
bool f=0;
void dg(int x,int sf)
{
	if(x==0)return;
	int ssf=sf;
	if(fq[x][sf]>=n)sf=0;
	dg(x-fq[x][sf],sf);
	if(fq[x][ssf]!=x)printf("1");
	for(int i=1;i<=fq[x][ssf];i++)
	{
		printf("0");
	}
}
void dfs(int x)
{
	if(f)return;
	if(x==cd+1)
	{
		for(int ks=0;ks<=cd;ks++)
		{
			for(int i=1;i<=ks;i++)
			{
				b[i]=s[i];
			}
			for(int i=ks+1;i<=ks+n;i++)
			{
				b[i]=a[i-ks];
			}
			for(int i=ks+n+1;i<=cd+n;i++)
			{
				b[i]=s[i-n];
			}
			int gs=0;
			for(int i=1;i<=cd+n;i++)
			{
				bool ff=0;
				for(int j=i;j<=cd+n;j++)
				{
					if(ff)
					{
						//printf("增:1,%d~%d\n",i,j);
						gs++;
						continue;
					}
					if(b[j]<a[j-i+1])
					{
						ff=1;
						//printf("增:2,%d~%d\n",i,j);
						gs++;
					}
					else if(b[j]>a[j-i+1] and !ff)
					{
						break;
					}
					else if(j-i+1<n)
					{
						//printf("增:3,%d~%d\n",i,j);
						gs++;
					}
				}
			}
			//printf("目前数组：");
			for(int i=1;i<=cd+n;i++)
			{
				//printf("%d ",b[i]);
			}
			//printf("\n个数%d\n",gs);
			if(gs==k)
			{
				for(int i=1;i<=cd+n;i++)
				{
					printf("%d",b[i]);
				}
				printf("\n");
				f=1;
				return;
			}
		}
		return;
	}
	s[x]=0;
	dfs(x+1);
	s[x]=1;
	dfs(x+1);
}
int js(int x)
{
	if(x<n)//只有长度小于n的被统计
	{
		//printf("js(%d)=%d\n",x,x*(x+1)/2);
		return x*(x+1)/2;
	}
	else
	{
		//printf("js(%d)=%d\n",x,n*(n-1)/2+(x-n+1)*(n-1));
		return n*(n-1)/2+(x-n+1)*(n-1);
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d%d",&n,&k);
		getchar();
		for(int i=1;i<=n;i++)
		{
			a[i]=getchar()-'0';
		}
		if(c<=3)
		{
			f=0;
			for(cd=0;cd<=15-n;cd++)
			{
				dfs(1);
				if(f)break;
			}
			if(!f)printf("Impossible\n");
		}
		else if(4<=c and c<=6)//最劣是01010010100101101010这种，但是不可能啊，我开个3000应该够了
		{
			memset(dp,0x3f,sizeof(dp));
			dp[0][0]=0;
			for(int i=1;i<=k;i++)
			{
				for(int j=1;j<=k;j++)
				{
					//printf("i%d,j%d\n",i,j);
					if(js(j)<=i)
					{
						if(dp[i-js(j)][1]+(js(j)==i?j:j+1)<dp[i][1])fq[i][1]=j;
						dp[i][1]=min(dp[i][1],dp[i-js(j)][1]+(js(j)==i?j:j+1));
						if(dp[i-js(j)][0]+(js(j)==i?j:j+1)<dp[i][0])fq[i][0]=j;
						dp[i][0]=min(dp[i][0],dp[i-js(j)][0]+(js(j)==i?j:j+1));
						if(j>=n)
						{
							if(dp[i-js(j)][0]+(js(j)==i?j:j+1)<dp[i][1])fq[i][1]=j;
							dp[i][1]=min(dp[i][1],dp[i-js(j)][0]+(js(j)==i?j:j+1));
						}
					}
				}
			}
			if(dp[k][1]>1e9)printf("Impossible\n");
			else
			{
				dg(k,1);
				printf("\n");
			}
		}
	}
}
//定义为现在凑出了x个，有没有包含原串的最小数量