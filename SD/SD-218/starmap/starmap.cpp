#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int C;
void init(int c, int t) {
	C=c;
    return;
}
int n,m,K;
struct po{
	unsigned long long x,y,z;
	bool operator<(po const&a)const
	{
		return x==a.x?(y==a.y?z<a.z:y<a.y):x<a.x;
	}
	void update(int a,int b)
	{
		int k=(a-1)*n+b;
		if(k<=60)x^=(1ll<<k);
		else if(k>60&&k<=120)y^=(1ll<<(k-60));
		else z^=(1ll<<(k-120));
		return ;
	}
	int getval()
	{
		return __builtin_popcountll(x)+__builtin_popcountll(y)+__builtin_popcountll(z);
	}
};
map<po,int>mp,nxt;
vector<int>vec;
void dfs(po x)
{
	if(mp[x]!=0)return ;
	mp[x]=x.getval();
	for(auto i:vec)
	{
		po y=x;
		for(int a=1;a<=n;a++)
			for(int b=a+1;b<=n;b++)
			{
				if(!((i>>(a-1))&1))continue;
				if(!((i>>(b-1))&1))continue;
				y.update(a,b);
			}
		dfs(y);
		if(mp[y]>mp[x])
		{
			mp[x]=mp[y];
			nxt[x]=i;
		}
	}
	return ;
}
int deg[505],fl[505][505],vis[505];
void starmap(int N, int M, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    n=N;m=M;K=k;
    mp.clear();nxt.clear();
    vec.clear();
    if(C<=2)
    {
    	for(int i=0;i<(1<<n);i++)
    		if(__builtin_popcountll(i)==K)
    			vec.push_back(i);
    	po st=po{0,0,0};
    	for(int i=0;i<m;i++)
    		st.update(u[i],v[i]);
    	dfs(st);
    	report(mp[st]);
    	return ;
	}
	if(C>=5&&C<=7)
	{
		int maxn=0;
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++)
				fl[i][j]=0;
		for(int i=0;i<m;i++)
			fl[u[i]][v[i]]=1;
		int id=0;
		for(int i=1;i<=n;i++)
		{
			for(int x=1;x<=n;x++)
				vis[x]=fl[min(i,x)][max(i,x)];
			for(int x=1;x<=n;x++)
				for(int y=x+1;y<=n;y++)
					if(x!=i&&y!=i&&!fl[x][y])
					{
						vis[x]^=1;
						vis[y]^=1;
					}
			int cnt=(n-1)*(n-2)/2,Cnt=0;
			for(int x=1;x<=n;x++)
			{
				if(i==x)continue;
				cnt+=vis[x];
				Cnt+=(vis[x]^1);
			}
			if(cnt+Cnt/2>maxn)
			{
				maxn=cnt+Cnt/2;
				id=i;
			}
		}
		report(maxn);
		for(int x=1;x<=n;x++)
			vis[x]=fl[min(id,x)][max(id,x)];
		vector<int>P,Vec; 
		for(int x=1;x<=n;x++)
			for(int y=x+1;y<=n;y++)
				if(x!=id&&y!=id&&!fl[x][y])
				{
					vis[x]^=1;
					vis[y]^=1;
					P.clear();
					P.push_back(x);
					P.push_back(y);
					P.push_back(id);
					invert(P);
				}
		for(int x=1;x<=n;x++)
		{
			if(id==x)continue;
			if(vis[x]==0)Vec.push_back(x);
		}
		int len=Vec.size();
		for(int i=0;i<len/2;i++)
		{
			P.clear();
			P.push_back(Vec[i*2]);
			P.push_back(Vec[i*2+1]);
			P.push_back(id);
			invert(P);
		}
		return ;
	}
	return ;
}
/*
不好笑
感觉没救了
这我咋做啊 
只会k=3
甚至不会指数级暴力
非常完蛋 
只有12分 
不是，这个暴力的意义堪比追忆吧
何意味 
*/
