#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n)
{
	std::vector<int> p(n,-1);
	std::map<std::pair<int,int>,int> tp{{{0,n-1},n}};
	std::vector<int> ml(n),mr(n);
	auto Query=[&tp](int l,int r)
	{
		if(tp.count({l,r}))
			return tp[{l,r}];
		return tp[{l,r}]=query(l,r);
	};
	for(int r=n-1;r>=0;r--)
	{
		mr[r]=Query(0,r);
		if(!mr[r]) break;
	}
	for(int l=0;l<n;l++)
	{
		ml[l]=Query(l,n-1);
		if(mr[l]) break;
	}
	for(int i=1;i<n;i++)
		if(mr[i]!=mr[i-1])
			p[i]=mr[i-1];
	for(int i=n-2;i>=0;i--)
		if(ml[i]!=ml[i+1])
			p[i]=ml[i+1];
	std::vector<std::pair<int,int>> seg(n,{0,n-1});
	for(int i=0;i<n;i++)
		if(p[i]!=-1)
			seg[p[i]]={i,i};
	for(int r=1;r<n;r++)
		if(mr[r]!=mr[r-1])
			for(int i=mr[r-1]+1;i<mr[r];i++)
				seg[i].second=std::min(seg[i].second,r-1);
	for(int l=n-2;l>=0;l--)
		if(ml[l]!=ml[l+1])
			for(int i=ml[l+1]+1;i<ml[l];i++)
				seg[i].first=std::max(seg[i].first,l+1);
	struct S{int v,l,r;};
	std::vector<S> ts(n);
	for(int i=0;i<n;i++)
		ts[i]={i,seg[i].first,seg[i].second};
	std::sort(ts.begin(),ts.end(),[](S a,S b){return a.r!=b.r?a.r<b.r:a.l<b.l;});
	std::set<int> x;
	for(int i=0;i<n;i++) x.insert(i);
	for(int i=0;i<n;i++)
	{
		int tp=*x.lower_bound(ts[i].l);
		x.erase(tp);
		p[tp]=ts[i].v;
	}
	return p;
}