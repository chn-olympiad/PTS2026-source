#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=105;
std::vector<int> v[N];
int dy[N];
bool pp(int x)
{
	for(int i=0;i<v[x].size();i++)
	{
		if(!dy[v[x][i]])
		{
			dy[v[x][i]]=x;
			return 1;
		}
		if(dy[v[x][i]]==-1)continue;
		int sz=dy[v[x][i]];
		dy[v[x][i]]=-1;
		if(pp(sz))
		{
			dy[v[x][i]]=x;
			return 1;
		}
		else
		{
			dy[v[x][i]]=sz;
		}
	}
	return 0;
}//匈牙利甲酸，不知道能不能过一些点
void init(int c, int t) {
	return;
}
int sz[N][N];
std::vector<int> pl;
bool vis[15];
bool sf[15];
int nn;
bool f=0;
void dfs(int step)
{
	if(f)return;
	if(step==nn+1)
	{
		//printf("pl:");
		//for(int i=1;i<=nn;i++)printf("%d ",pl[i-1]);
		//printf("\n");
		for(int i=1;i<=nn;i++)
		{
			for(int j=i;j<=nn;j++)
			{
				//printf("i%d,j%d\n",i,j);
				memset(vis,0,sizeof(vis));
				for(int k=i;k<=j;k++)
				{
					vis[pl[k-1]]=1;
				}
				int ans=0;
				for(;vis[ans];ans++);
				if(ans!=sz[i][j])
				{
					return;
				}
			}
		}
		f=1;
		return;
	}
	for(int i=0;i<nn;i++)
	{
		if(!sf[i])
		{
			sf[i]=1;
			pl.push_back(i);
			//printf("pb:%d\n",i);
			dfs(step+1);
			if(f)return;
			pl.pop_back();
			//printf("po:%d\n",i);
			sf[i]=0;
		}
	}
}
std::vector<int> perm(int n) {
	nn=n;
	memset(vis,0,sizeof(vis));
	memset(sf,0,sizeof(sf));
	pl.resize(0);
	memset(sz,0,sizeof(sz));
	f=0;
	for(int i=1;i<=n;i++)v[i].resize(0);
	memset(dy,0,sizeof(dy));
	for(int i=1;i<=n;i++)//不行啊，5050次直接炸了，那不打甲酸了？逝世吧，不查自己影响应该不会很小吧
	{
		for(int j=i;j<=n;j++)
		{
			if(i!=j or n<=10)sz[i][j]=query(i-1,j-1);
		}
	}
	if(n<=10)
	{
		dfs(1);
		return pl;
	}
}
//数据范围10: 我甚至可以所有的都查一遍
//那么就直接枚举这个排列都可以，或者可以查，l~r比l~r-1从x增加到了y说明r这个点在x到y之间，是不是只要这样都行？
//看看25分暴力：直接全部询问一遍，然后就可以确定0的位置，然后可以确定每个数有一个区间，但是不一定在这个区间都行
//这个最小值我们可以通过它找数，就是比如1~n-1，0~n-2这种可以直接确定一个数，然后如果0~n-3更小，那又确定了一个，否则就更大，
//未出现最小值x说明0~x-1都出现了，并且没有x，那么只要满足这很多条件就是对的，怎么求？最终可以对每个数求一个这个数能在那些点，
//然后满足这个条件就行了，转换成二分图，则是一个二分图匹配问题，每次只需要看1.能匹配，则直接匹配，2.不能匹配，有人了，
//看看那个人能不能换，否则自己就看下一个？不对，是pp(x)会依次枚举x可以去的地方，如果可以那就可以，否则，如果pp(占地的人)，那么
//就换，否则不换。不是我***写不出来匈牙利￥￥#@￥！#@#！