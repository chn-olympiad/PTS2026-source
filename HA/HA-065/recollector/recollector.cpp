#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
inline long long inv(long long p)
{
	long long ans=1,q=mod-2;
	while(q!=0)
	{
		if(q&1)
		{
			ans=(ans*p)%mod;
		}
		p=(p*p)%mod;
		q>>=1;
	}
	return ans;
}
struct pk
{
	int node,height;
	pk(int a,int b){node=a;height=b;};
};
int bian[10005][2],node[5005],biantot=1,lkund[5005],n;
long long len[5005],lku[5005],mp[1505][1505],dp[1505][1505],ans,u1[1505][1505];
queue<pk> qe;
/*
dp[n][m]表示节点n选择长度为m时的概率 
*/
bitset<10005> flag;//recall
inline void link(int u,int v)
{
	bian[biantot][0]=v;
	bian[biantot][1]=node[u];
	node[u]=biantot++;
}
void dfs(int p=1)
{
	long long sum=0;
	int tot=0;
	flag[p]=1;
	for(int i=node[p];i;i=bian[i][1])
	{
		if(flag[bian[i][0]]==0)//my嘞son
		{
			dfs(bian[i][0]);
			sum=(sum+len[bian[i][0]])%mod;
			lku[tot]=len[bian[i][0]];
			lkund[tot]=bian[i][0];
			++tot;
		}
	}
	if(sum==0)
		len[p]=1;
	else
		for(int i=0;i<tot;i++)
		{
			len[p]=(len[p]+(((lku[i]+1)*lku[i])%mod)*inv(sum))%mod;
			mp[p][lkund[i]]=mp[lkund[i]][p]=(lku[i]*inv(sum))%mod;
			u1[p][lkund[i]]=u1[lkund[i]][p]=((sum-lku[i])*inv(sum))%mod;
		}
	return ;
}
void bfs()
{
	qe.push(pk(1,1));
	while(!qe.empty())
	{
		int p=qe.front().node,h=qe.front().height;qe.pop();flag[p]=0;
		for(int i=node[p];i;i=bian[i][1])
		{
			if(flag[bian[i][0]])
			{
				for(int j=1;j<=h;j++)
				{
					//选or不选?
					dp[bian[i][0]][j]=(((mp[p][bian[i][0]]*dp[p][j-1])%mod) + (((u1[p][bian[i][0]])*dp[p][j])%mod))%mod;
					ans=(ans+(h-j)*dp[bian[i][0]][j])%mod;
				}
				qe.push(pk(bian[i][0],h+1));
			}
		}		
	}
	return ;
}
void init_()
{
	
	while(!qe.empty())qe.pop();
	biantot=1;
	for(int i=0;i<=n;i++)
	{	
		node[i]=0;
		len[i]=0;
		for(int j=0;j<=n;j++)
			dp[i][j]=0;
	}
	dp[1][0]=1;
	ans=0;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t; 
	cin>>c>>t;
	while(t--)
	{
		cin>>n;
		init_();
		for(int i=1;i<n;++i)
		{
			int u,v;
			cin>>u>>v;
			link(u,v);
			link(v,u);
		}
		dfs();
		bfs();
		cout<<ans<<'\n';
	} 
	return 0;
}
/*
8:18 好久没写代码了，不慌
8:24 下载了试题(为什么准考证前面一定有0,好麻烦) 
8:30 高级解压密码Win@2026SX_Day1#AK! T1:recollector(致敬recall)
8:37 演草纸好薄,666逆元+数剖+期望
8:40 凭着记忆敲出来了快速幂 
8:45 凭着记忆敲出来了链式前向星 
9:06 子节点到根的路径唯一 
9:57 套dp 
10:07 0对期望一定没贡献 
10:23 套bfs 
10:56 错了 
11:43 重链长一定是树高 12:10->错的
12:46 修改了一下，仍然错误.不过3能过了,而且错误点从2->1 
*/
