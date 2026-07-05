#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
constexpr char _char='-';
inline int read()
{
	int x=0;bool f=0;char c=getchar();
	while(c<'0'||c>'9')f^=(c==_char),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return f?-x:x;
}
inline void towrite(int x)
{
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
inline void write(int x)
{
	if(x<0)putchar(_char),x=-x;
	if(x>9)towrite(x/10);
	putchar((x%10)^48);
}
constexpr int N=30002;
map<pair<int,int>,int>mp;
int Query(int l, int r)
{
	if(mp.find({l,r})!=mp.end())return mp[{l,r}];
	return mp[{l,r}]=query(l,r);
}
int cid;
void init(int c, int t){cid=c;return;}
int n,nn,pos[N],ans[N];
void todo(){n=nn;return;}
queue<int>q,q2;
int dfs0(int l,int r)
{
	if(l==r)return l;
	int mid=(l+r)>>1;
	if(Query(l,mid))return dfs0(l,mid);
	return dfs0(-~mid,r);
}
void dfs(int l,int r,int x)
{
	if(l==1&&r==n)return;
	if(l==1||(Query(1,r)==x+1))
	{
		int k=Query(l,r+1)-1;
		if(k==x)
		{
			q.push(r+1);
			return dfs(l,r+1,k);
		}
		else
		{
			pos[x+1]=r+1,ans[r+1]=x+1;
			for(int i=2;x+i<=k;i=-~i)pos[x+i]=q.front(),ans[q.front()]=x+i,q.pop();
			return dfs(l,r+1,k);
		}
	}
	else
	{
		int k=Query(l-1,r)-1;
		if(k==x)
		{
			q.push(l-1);
			return dfs(l-1,r,k);
		}
		else
		{
			pos[x+1]=l-1,ans[l-1]=x+1;
			for(int i=2;x+i<=k;i=-~i)pos[x+i]=q.front(),ans[q.front()]=x+i,q.pop();
			return dfs(l-1,r,k);
		}
	}
}
std::vector<int> perm(int n)
{
	nn=n,mp.clear(),mp[{1,n}]=n;
	todo();
	for(int i=0;i<n;i=-~i)pos[i]=ans[i]=-1;
	pos[0]=dfs0(1,n),ans[pos[0]]=0;
	dfs(pos[0],pos[0],0);
	int qq[N]={},cnt=0,num=0;
	while(!q.empty())qq[++cnt]=q.front(),q.pop();
	if(qq[cnt]>qq[1])sort(qq+1,qq+cnt+1,greater<int>());
	else sort(qq+1,qq+cnt+1);
	for(int i=0;i<n;i=-~i)if(pos[i]==-1)pos[i]=qq[++num],ans[qq[num]]=i;
	vector<int>anss;
	for(int i=1;i<=n;i=-~i)anss.push_back(ans[i]);
	return anss;
}
/*
询问次数 2n+logn 次，实际上卡不到。 
期望得分 [76,100]。 
最高的一次了。 
实际上几乎不可能达到理论下限。当然理论上限也不可能（： 
*/
