#include"perm.h"
#include<cstdlib>
#include<cstring>
#include<algorithm>
#include<set>
#include<map>
#define N 30005 
#define ll long long
#define ul unsigned long long
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define rf(i,r,l) for(int i=r;i>=l;i--)
#define sym() system("pause")
#define mem(x) memset(x,0,sizeof(x))
int C,nn,m,k,L,R,mex,op,x,y,z;
std::map<int,int>mp;
void swap(int &x,int &y){int t=x;x=y;y=t;}
int max(int x,int y){return x>y?x:y;}
int min(int x,int y){return x<y?x:y;}
int gs(int l,int r){if(!mp[l*nn+r])mp[l*nn+r]=query(l,r)+1;return mp[l*nn+r]-1;}
void dfs1(int l,int r)
{
	if(l==r){L=R=l;return;}
	int mid=l+r>>1;
	if(gs(l,mid))dfs1(l,mid);
	else dfs1(mid+1,r);
}
void dfs2(int l,int r,bool f)
{
	if(l==r){x=l;return;}
	int mid=l+r>>1;
	if(!f)
	{
		int y=gs(mid+1,R);
		if(y>mex)dfs2(mid+1,r,f);
		else dfs2(l,mid,f);
	}
	else
	{
		int y=gs(L,mid);
		if(y>mex)dfs2(l,mid,f);
		else dfs2(mid+1,r,f);
	}
}
void init(int c,int t){
	C=c;
	return;
}
std::vector<int>perm(int n)
{
	nn=n;
	mex=1;mp.clear();
	std::set<int>s;
	fo(i,0,n-1)s.insert(i);
	std::vector<int>ans(n);
	if(9<=C&&C<=10)
	{
		L=R=0;
		ans[0]=0;s.erase(0);
	}
	else
	{
		dfs1(0,n-1);
		ans[L]=0;s.erase(L);
	}
	while(mex<n)
	{
		if(9<=C&&C<=10)
		{
			int y;
			for(x=R+1;(y=gs(0,x))<=mex;x++);
			ans[x]=mex;s.erase(x);
			fo(i,mex+1,y-1)
			{
				auto it=s.lower_bound(min(x,L));
				ans[*it]=i;
				s.erase(it);
			}
			R=x;mex=y;
		}
		else if(L&&gs(0,R)>mex)
		{
			dfs2(0,L-1,0);
			int y=gs(x,R);
			ans[x]=mex;s.erase(x);
			fo(i,mex+1,y-1)
			{
				auto it=s.lower_bound(min(x,L));
				ans[*it]=i;
				s.erase(it);
			}
			L=x;mex=y;
		}
		else
		{
			dfs2(R+1,n-1,1);
			int y=gs(L,x);
			ans[x]=mex;s.erase(x);
			fo(i,mex+1,y-1)
			{
				auto it=s.lower_bound(min(x,L));
				ans[*it]=i;
				s.erase(it);
			}
			R=x;mex=y;
		}
	}
	return ans;
}
