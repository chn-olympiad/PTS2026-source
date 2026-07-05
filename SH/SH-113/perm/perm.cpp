#include "perm.h"

const int N=30004;
struct Node
{
	int l,r;
	int ans;
};
std::vector<Node> q;
int cc;
void init(int c, int t) {
	cc=c;
    return;
}
int get(int l,int r)
{
	if(cc==11||cc==12)
	{
		int len=q.size();
		if(q[len-1].l==l&&q[len-1].r==r)
			return q[len-1].ans;
	}
	else
		for(int i=q.size()-1;i>0;i--)
			if(q[i].l==l&&q[i].r==r)
				return q[i].ans;
	Node t;
	t.l=l,t.r=r;
	t.ans=query(l,r);
	q.push_back(t);
	return t.ans;
}
std::vector<int> perm(int n) {
	std::vector<int> Ans;
	int a[N];
	q.clear();
	for(int i=0;i<n;i++) a[i]=-1;
	int l=0,r=n-1,mid,ans=0,qu;
	while(l<=r)
	{
		mid=(l+r)/2;
		qu=get(l,mid);
		if(qu)
			r=mid-1,ans=mid;
		else
			l=mid+1;
	}
	a[ans]=0;l=ans,r=ans;
	for(int k=1;k<n;k++)
	{
		int ll=0,rr=n-1;
		if(get(l,r)>k)
		{
			for(int i=l+1;i<r;i++)
				if(a[i]==-1)
				{
					a[i]=k;
					break;
				}
			continue;
		}
		else if(get(0,r)>k)
		{
			ll=0,rr=l-1,ans=0;
			while(ll<=rr)
			{
				mid=(ll+rr)/2;
				qu=get(mid,r);
				if(qu>k)
					ll=mid+1,ans=mid;
				else
					rr=mid-1;
			}
			a[ans]=k;
			l=ans;
		}
		else if(get(l,n-1)>k)
		{
			ll=r+1,rr=n-1,ans=n-1;
			while(ll<=rr)
			{
				mid=(ll+rr)/2;
				qu=get(l,mid);
				if(qu>k)
					rr=mid-1,ans=mid;
				else
					ll=mid+1;
			}
			a[ans]=k;
			r=ans;
		}
	}
	for(int i=0;i<n;i++)
		Ans.push_back(a[i]);
    return Ans;
}
