#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
void init(int c,int t)
{
    C=c;
}
int vis[114514];
inline int q(const int &l,const int &r)
{//cerr<<"q"<<' '<<l<<' '<<r<<endl;
	if(l==0&&vis[r]!=-1)return vis[r];//cerr<<"++\n";
	return query(l,r);
}
int fa[114514];
int find(int x){return fa[x]==x?x:fa[x]=find(fa[x]);
}
vector<int> perm(int n)
{
	memset(vis,-1,sizeof(vis));
	vis[n-1]=n;
	int L=0,R=n-1;
	if(C==9||C==10)R=0,vis[0]=1;
	else while(L<R)
	{
		int mid=L+R>>1;
		if((vis[mid]=q(0,mid))>0)R=mid;
		else L=mid+1;
	}
	vector<int> ans(n);
	ans[R]=0;
	if(C==11||C==12)
	{
		for(int now=1;now<n;++now)
		{
			if(q(0,R)>now)
			{
				ans[--L]=now;
			}
			else
			{
				ans[++R]=now;
			}
		}
		return ans;
	}
	for(int i=0;i<n;i++)fa[i]=i;
	if(R<n-1)fa[R]=R+1;
	if(C==13||C==14)
	{
		for(int now=1;now<n;++now)
		{//cerr<<now<<endl;
			if(C!=9&&C!=10&&q(0,R)>now)
			{
				int t;
				int LL=0,RR=L-1;
				while(LL<RR)
				{
					int mid=LL+RR+1>>1;
					if(q(mid,R)>now)LL=mid;
					else RR=mid-1;
				}
				t=q(L=LL,R);
				ans[L]=now;
				if(L<n-1)fa[L]=find(L+1);
				--t;
				int l=L;
				while(now<t)ans[l=find(l)]=++now,fa[l]=(l==n-1?l:find(fa[l+1]));
			}
			else
			{
				int t;
				int LL=R+1,RR=n-1;
				while(LL<RR)
				{
					int mid=LL+RR>>1;
					if(q(L,mid)>now)RR=mid;
					else LL=mid+1;
				}
				t=q(L,R=RR);
				ans[R]=now;
				if(R<n-1)fa[R]=find(R+1);
				--t;
				int l=L;
				while(now<t)ans[l=find(l)]=++now,fa[l]=(l==n-1?l:find(fa[l+1]));
			}
		}
		return ans;
	}
	for(int now=1;now<n;++now)
	{//cerr<<now<<endl;
		if(C!=9&&C!=10&&q(0,R)>now)
		{
			int t;
			while((t=q(--L,R))<=now);
			ans[L]=now;
			if(L<n-1)fa[L]=find(L+1);
			--t;
			int l=L;
			while(now<t)ans[l=find(l)]=++now,fa[l]=(l==n-1?l:find(fa[l+1]));
		}
		else
		{
			int t;
			while((t=q(L,++R))<=now);
			ans[R]=now;
			if(R<n-1)fa[R]=find(R+1);
			--t;
			int l=L;
			while(now<t)ans[l=find(l)]=++now,fa[l]=(l==n-1?l:find(fa[l+1]));
		}
	}
//	for(int x:ans)cerr<<x<<' ';cerr<<endl;
    return ans;
}
