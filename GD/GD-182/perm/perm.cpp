#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t);
void init(int c,int t)
{
	
}
std::vector<int> perm(int n);
int query(int l,int r);
namespace solve
{
	map<pair<int,int>,int> mp;
	int p[30010];
	int query(int l,int r)
	{
//		cout<<"query("<<l<<','<<r<<")\n";
		l--;r--;
		if(mp[{l,r}]) return mp[{l,r}];
		int q=::query(l,r);
		return mp[{l,r}]=q;
	}
	std::vector<int> perm(int n)
	{
		memset(p,-1,sizeof p);
		mp.clear();
		int l=1,r=n,mid,res;
		while(l<=r)
		{
			mid=l+r>>1;
			int q=query(l,mid);
			if(!q) l=mid+1;
			else res=mid,r=mid-1;
		}
		p[res]=0;
		int l2=1,r2=n-1,mid2,res2;
//		cout<<"!\n";
		while(l2<=r2)
		{
			mid2=l2+r2>>1;
			int qpos=mid2+(mid2>=res),ql=l2+(l2>=res),qr=r2+(r2>=res);
			if(qpos<res)
			{
				int q=query(qpos,max(qr,res));
				if(q==1) r2=mid2-1;
				else l2=mid2+1,res2=qpos;
			}
			else
			{
				int q=query(min(ql,res),qpos);
				if(q==1) l2=mid2+1;
				else r2=mid2-1,res2=qpos;
			}
		}
		p[res2]=1;
		int nowl=min(res,res2),nowr=max(res,res2);
//		cout<<"nowl,nowr="<<nowl<<','<<nowr<<'\n';
		for(int i=2;i<n;i++)
		{
//			cout<<"i="<<i<<'\n';
			int q=query(nowl,nowr);
			if(q>i)
			{
				for(int j=nowl+1;j<nowr;j++) if(!~p[j])
				{
					p[j]=i++;
					if(i==q) break;
				}
			}
			if(i>=n) break;
			int nl=1,nr=n-(nowr-nowl+1),nmid,nres;
			while(nl<=nr)
			{
				nmid=nl+nr>>1;
				int qmid=nmid+(nmid>=nowl)*(nowr-nowl+1),ql=nl+(nl>=nowl)*(nowr-nowl+1),qr=nr+(nr>=nowl)*(nowr-nowl+1);
//				cout<<"nmid,qmid="<<nmid<<','<<qmid<<'\n';
				if(qmid>nowl)
				{
					int q=query(min(ql,nowl),qmid);
					if(q==i) nl=nmid+1;
					else nr=nmid-1,nres=qmid;
				}
				else
				{
					int q=query(qmid,max(qr,nowr));
					if(q==i) nr=nmid-1;
					else nl=nmid+1,nres=qmid;
				}
			}
//			if(i==4) cout<<"nres="<<nres<<'\n';
			nowl=min(nowl,nres);nowr=max(nowr,nres);
			p[nres]=i;
		}
		vector<int> ret;
		for(int i=1;i<=n;i++) ret.push_back(p[i]);
		return ret;
	}
}
std::vector<int> perm(int n)
{
	return solve::perm(n);
}

