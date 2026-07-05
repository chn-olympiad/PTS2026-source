#include "perm.h"
#include<bits/stdc++.h>
#define ll int
using namespace std; 
void init(int c, int t) 
{
    return;
}
bool use[30005];
struct px
{
	ll l,r;
	bool operator<(const px&b)const
	{
		return r-l+1<b.r-b.l+1;
	}
}a[30005];
ll tr[120005];
#define ls(id) id*2
#define rs(id) id*2+1
vector<ll>p;
void build(ll id,ll l,ll r)
{
	if(l==r)
	{
		tr[id]=(p[l]==-1?l:-1);return;
	}
	ll mid=l+r>>1;
	build(ls(id),l,mid);
	build(rs(id),1+mid,r);
	tr[id]=max(tr[ls(id)],tr[rs(id)]);
}
void upd(ll id,ll l,ll r,ll ml)
{
	if(l==r)
	{
		tr[id]=-1;return;
	}
	ll mid=l+r>>1;
	if(ml<=mid)upd(ls(id),l,mid,ml);
	else upd(rs(id),mid+1,r,ml);
	tr[id]=max(tr[ls(id)],tr[rs(id)]);
}
ll qy(ll id,ll l,ll r,ll ml,ll mr)
{
	if(ml<=l&&r<=mr)return tr[id];
	ll mid=l+r>>1,res=-1;
	if(ml<=mid)res=max(qy(ls(id),l,mid,ml,mr),res);
	if(mr>mid)res=max(qy(rs(id),1+mid,r,ml,mr),res);
	return res;
}
ll prea[30005];
std::vector<int> perm(int n) 
{
	vector<ll>().swap(p);
	p.resize(n);
    for(ll i=0;i<n;++i)p[i]=-1,a[i]=(px){0,n-1};
    memset(use,0,sizeof(use));
    ll now,yl,z;
    prea[n-1]=n;
    bool ok=0;
    for(ll i=n-2;i>=0;--i)
    {
    	if(!(prea[i]=query(0,i)))
		{
			z=i+1,yl=now=prea[i+1];
			ok=1;
			break;
		}
	}
	if(!ok)z=0,now=yl=1;
	p[z]=0;
	vector<pair<ll,ll>>pre,suf;
	for(ll i=0;i<yl;++i)a[i].r=z-1;
	for(ll i=z+1;i<n;++i)
	{
		ll ls;
		if((ls=prea[i])!=now)
		p[i]=now,now=ls,suf.emplace_back(make_pair(i,now));
	}
	ll yr=now=query(z,n-1);
	for(ll i=0;i<yr;++i)a[i].l=z+1;
	for(ll i=z-1;i>=0;--i)
	{
		ll ls;
		if((ls=(i?query(i,n-1):n))!=now)
		p[i]=now,now=ls,pre.emplace_back(make_pair(i,now));
	}
	for(ll i=0;i<n;++i)
		if(p[i]!=-1)
		use[p[i]]=1;
	ll lsn=yr;
	for(auto it:pre)
	{
		for(ll i=lsn;i<it.second;++i)
			if(!use[i])
			a[i].l=it.first;
		lsn=it.second;
	}
	lsn=yl;
	for(auto it:suf)
	{
		for(ll i=lsn;i<it.second;++i)
			if(!use[i])
			a[i].r=it.first;
		lsn=it.second;
	}
	vector<pair<px,ll>>c;
	for(ll i=0;i<n;++i)
		if(!use[i])
		c.emplace_back(make_pair(a[i],i));
	build(1,0,n-1);
	sort(c.begin(),c.end());
	for(auto it:c)
	{
		ll where=qy(1,0,n-1,it.first.l,it.first.r);
		p[where]=it.second;
		upd(1,0,n-1,where);
	}
	return p;
}
//哦你是个排列
//假装你知道 0 的位置
//2n 是好办的，二分出 0 维护 [l,r] 区间即可
//n+log n 也好办 
//纵使双翼沾上难以洗清的血污，我依然奋力前行直到彼岸  
//哦哦哦直接扫一边扫到 0 即可！  
//for I know I always go with you~ 