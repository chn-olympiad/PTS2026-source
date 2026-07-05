#include "perm.h"
#include<vector>
#include<unordered_map>
#include<algorithm>
#include<iostream>
using namespace std;

int query(int l,int r);

int tc_id,T,n;
// struct lazysegtree
// {
// 	int tree[120010],lazy[120010];
// 	void build(int now,int l,int r)
// 	{
// 		lazy[now]=n;
// 		if(l==r)
// 		{
// 			tree[now]=n;
// 			return;
// 		}
// 		int mid=(l+r)>>1;
// 		build(now<<1,l,mid);
// 		build(now<<1|1,mid+1,r);
// 		tree[now]=min(tree[now<<1],tree[now<<1|1]);
// 	}
// 	void pushdown(int now)
// 	{
// 		if(lazy[now]!=n)
// 		{
// 			tree[now<<1]=min(tree[now<<1],lazy[now]);
// 			tree[now<<1|1]=min(tree[now<<1|1],lazy[now]);
// 			lazy[now<<1]=tree[now<<1];
// 			lazy[now<<1|1]=tree[now<<1|1];
// 			lazy[now]=n;
// 		}
// 	}
// 	void update(int now,int l,int r,int x,int y,int v)
// 	{
// 		if(r<x||l>y) return;
// 		if(x<=l&&r<=y)
// 		{
// 			tree[now]=min(tree[now],v);
// 			lazy[now]=min(tree[now],v);
// 			return;
// 		}
// 		pushdown(now);
// 		int mid=(l+r)>>1;
// 		if(x<=mid) update(now<<1,l,mid,x,y,v);
// 		if(y>mid) update(now<<1|1,mid+1,r,x,y,v);
// 		tree[now]=min(tree[now<<1],tree[now<<1|1]);
// 	}
// 	int query(int now,int l,int r,int x,int y)
// 	{
// 		if(r<x||l>y) return n+1;
// 		if(x<=l&&r<=y) return tree[now];
// 		pushdown(now);
// 		int mid=(l+r)>>1;
// 		if(y<=mid) return query(now<<1,l,mid,x,y);
// 		else if(x>mid) return query(now<<1|1,mid+1,r,x,y);
// 		else return min(query(now<<1,l,mid,x,y),query(now<<1|1,mid+1,r,x,y));
// 	}
// }get_mex_st;

long long get(int x,int y)
{
	x++,y++;
	return (x<<16ll)+y;
}

unordered_map<long long,int>mp;

int my_query(int l,int r)
{
	if(mp.count(get(l,r))) return mp[get(l,r)];
	return mp[get(l,r)]=query(l,r);
}

void init(int c,int t)
{
	tc_id=c,T=t;
	return;
}

int where[30010][2],cnt;

int get_0(int l,int r)
{
	if(l==r) return l;
	int mid=(l+r)>>1;
	if(query(l,mid)==0) return get_0(mid+1,r);
	else return get_0(l,mid);
}

int get_num_left(int l,int r,int R,int tar)
{
	if(l>=r)
	{
		if(my_query(l,R)<=tar) return -1;
		return l;
	}
	int mid=(l+r)>>1;
	if(my_query(mid+1,R)>tar) return get_num_left(mid+1,r,R,tar);
	else return get_num_left(l,mid,R,tar);
}

int get_num_right(int l,int r,int L,int tar)
{
	if(l>=r)
	{
		if(my_query(L,r)<=tar) return -1;
		return l;
	}
	int mid=(l+r)>>1;
	if(my_query(L,mid)>tar) return get_num_right(l,mid,L,tar);
	else return get_num_right(mid+1,r,L,tar);
}

struct range
{
	int l,r,num;
};
bool cmp(range a,range b)
{
	if(a.r>b.r) return 1;
	else if(a.r==b.r&&a.l<b.l) return 1;
	else return 0;
}
bool cmp2(range a,range b)
{
	if(a.l<b.l) return 1;
	else if(a.l==b.l&&a.r<b.r) return 1;
	else return 0;
}
bool cmp3(range a,range b)
{
	if(a.r-a.l+1<b.r-b.l+1) return 1;
	else if(a.r-a.l+1==b.r-b.l+1&&a.l<b.l) return 1;
	else if(a.r-a.l+1==b.r-b.l+1&&a.l==b.l&&a.r<b.r) return 1;
	else return 0;
}

vector<range>mex_ranges[30010];

struct segtree
{
	int tree[120010];
	void build(int now,int l,int r)
	{
		if(l==r)
		{
			tree[now]=1;
			return;
		}
		int mid=(l+r)>>1;
		build(now<<1,l,mid);
		build(now<<1|1,mid+1,r);
		tree[now]=tree[now<<1]+tree[now<<1|1];
	}
	void update(int now,int l,int r,int x)
	{
		if(l==r)
		{
			tree[now]=0;
			return;
		}
		int mid=(l+r)>>1;
		if(x<=mid) update(now<<1,l,mid,x);
		else update(now<<1|1,mid+1,r,x);
		tree[now]=tree[now<<1]+tree[now<<1|1];
	}
	int get_l(int now,int l,int r)
	{
		if(l==r) return l;
		int mid=(l+r)>>1;
		if(tree[now<<1]) return get_l(now<<1,l,mid);
		else return get_l(now<<1|1,mid+1,r);
	}
	int query_l(int now,int l,int r,int x,int y)
	{
		if(!tree[now]) return n;
		if(x<=l&&r<=y) return get_l(now,l,r);
		int mid=(l+r)>>1;
		if(y<=mid) return query_l(now<<1,l,mid,x,y);
		else if(x>mid) return query_l(now<<1|1,mid+1,r,x,y);
		else return min(query_l(now<<1,l,mid,x,y),query_l(now<<1|1,mid+1,r,x,y));
	}
	int get_r(int now,int l,int r)
	{
		if(l==r) return l;
		int mid=(l+r)>>1;
		if(tree[now<<1|1]) return get_r(now<<1|1,mid+1,r);
		else return get_r(now<<1,l,mid);
	}
	int query_r(int now,int l,int r,int x,int y)
	{
		if(!tree[now]) return -1;
		if(x<=l&&r<=y) return get_r(now,l,r);
		int mid=(l+r)>>1;
		if(x>mid) return query_r(now<<1|1,mid+1,r,x,y);
		else if(y<=mid) return query_r(now<<1,l,mid,x,y);
		else return max(query_r(now<<1,l,mid,x,y),query_r(now<<1|1,mid+1,r,x,y));
	}
}get_id_st;

vector<int>perm(int n)
{
	::n=n;
	mp.clear();
	// get_mex_st.build(1,0,n-1);
	for(int i=0;i<n;i++)
	{
		mex_ranges[i].clear();
		where[i][0]=where[i][1]=-1;
	}
	int curl,curr;
	curl=curr=where[0][0]=where[0][1]=get_0(0,n-1);
	for(int i=0;i<n;i++)
	{
		if(i==curl) mex_ranges[1].push_back({i,i,++cnt});
		else mex_ranges[0].push_back({i,i,++cnt});
	}
	for(int i=0;i<=n;i++)
	{
		for(auto [l,r,id]:mex_ranges[i])
		{
			int to_left=get_num_left(0,l-1,r,i+1),to_right=get_num_right(r+1,n-1,l,i+1);
			if(to_left!=-1) mex_ranges[my_query(to_left,r)].push_back({to_left,r,++cnt});
			if(to_right!=-1) mex_ranges[my_query(l,to_right)].push_back({l,to_right,++cnt});
		}
		sort(mex_ranges[i].begin(),mex_ranges[i].end(),cmp);
		vector<range>tmp;
		for(int j=0;j<mex_ranges[i].size();j++)
		{
			auto [l,r,id]=mex_ranges[i][j];
			int k=j+1;
			if(k==mex_ranges[i].size())
			{
				tmp.push_back(mex_ranges[i][j]);
				break;
			}
			if(mex_ranges[i][k].l==l)
			{
				while(k<mex_ranges[i].size()&&mex_ranges[i][k].l==l) k++;
				k--;
				tmp.push_back(mex_ranges[i][k]);
				j=k;
			}
			else if(mex_ranges[i][k].r==r)
			{
				while(k<mex_ranges[i].size()&&mex_ranges[i][k].r) k++;
				k--;
				tmp.push_back(mex_ranges[i][k]);
				j=k;
			}
			else tmp.push_back(mex_ranges[i][j]);
		}
		mex_ranges[i].swap(tmp);
	}
	int lstnum=0;
	for(int i=1;i<=n;i++)
	{
		if(mex_ranges[i].empty()) continue;
		int nxtl=-1,nxtr=-1;
		for(auto [l,r,num]:mex_ranges[i])
		{
			if(nxtl==-1) nxtl=l,nxtr=r;
			else nxtl=max(nxtl,l),nxtr=min(nxtr,r);
		}
		if(i==1)
		{
			lstnum=1;
			curl=nxtl,curr=nxtr;
			continue;
		}
		if(nxtl!=curl) where[lstnum][0]=where[lstnum][1]=nxtl;
		else if(nxtr!=curr) where[lstnum][0]=where[lstnum][1]=nxtr;
		do
		{
			lstnum++;
			where[lstnum][0]=nxtl;
			where[lstnum][1]=nxtr;
		}while(lstnum<i);
		curl=nxtl,curr=nxtr;
	}
	get_id_st.build(1,0,n-1);
	vector<range>nums;
	vector<int>ans(n);
	for(int i=0;i<n;i++) ans[i]=-1;
	for(int i=0;i<n;i++)
	{
		if(where[i][0]==where[i][1])
		{
			ans[where[i][0]]=i;
			get_id_st.update(1,0,n-1,where[i][0]);
			continue;
		}
		nums.push_back({where[i][0],where[i][1],i});
	}
	sort(nums.begin(),nums.end(),cmp3);
	for(auto [l,r,num]:nums)
	{
		if(ans[l]==-1)
		{
			ans[l]=num;
			get_id_st.update(1,0,n-1,l);
		}
		else if(ans[r]==-1)
		{
			ans[r]=num;
			get_id_st.update(1,0,n-1,r);
		}
		else
		{
			int where1=get_id_st.query_l(1,0,n-1,l,r),where2=get_id_st.query_r(1,0,n-1,l,r);
			if(where1-l<r-where2)
			{
				ans[where1]=num;
				get_id_st.update(1,0,n-1,where1);
			}
			else
			{
				ans[where2]=num;
				get_id_st.update(1,0,n-1,where2);
			}
			// for(int i=1;l+i<=r-i;i++)
			// {
			// 	if(ans[l+i]==-1)
			// 	{
			// 		ans[l+i]=num;
			// 		break;
			// 	}
			// 	if(ans[r-i]==-1)
			// 	{
			// 		ans[r-i]=num;
			// 		break;
			// 	}
			// }
		}
	}
	return ans;
}