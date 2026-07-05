#include <bits/stdc++.h>
#include "perm.h"

#define int long long

using namespace std; 

bool fl;

void init(int c,int t)
{
	if((c==9)||(c==10)) fl=1;
	return;
}

int get0(int l,int r)
{
	if(l==r) return l;
	int mid=l+r>>1;
	if(query(l,mid)>0) return get0(l,mid);
	else return get0(mid+1,r);
}

vector<int> perm(int n)
{
	int p0;
	if(!fl) p0=get0(0,n-1);
	else p0=0;
	vector<int> res(n);
	vector<int> bel(n),le(n),ri(n);
	set<int> s;
	int block=(int)pow(n,1.0/3);
//	cout<<block<<" ";
	for(int i=0;i<n;i++) bel[i]=i/block,s.insert(i);
	for(int i=0;i<=bel[n-1];i++) le[i]=i*block,ri[i]=min(n-1,(i+1)*(int)block-1);
	res[p0]=0;
	s.erase(p0);
	int l=p0,r=p0;
	for(int num=1;num<n;)
	{
		bool f=(l==0);
		if(!f) 
		{
			if(query(l,n-1)>num)
			{
				f=1;
			}
		}
		if(f)
		{
			int blk=bel[r];
			while(query(l,ri[blk])<=num) blk++;
			int last=0;
			r=max(l,le[blk]);
			while((last=query(l,r))<=num) r++;                                                                                                    
			res[r]=num;
			s.erase(r);
			for(int i=num+1;i<last;i++)
			{
				auto it=s.lower_bound(l);
				int pos=(*it);
				s.erase(pos);
				res[pos]=i;				
			}
			num=last;
		}
		else
		{
			int blk=bel[l];
			while(query(le[blk],r)<=num) blk--;
			l=min(r,ri[blk]);
			int last=0;
			while((last=query(l,r))<=num) l--;
			res[l]=num;
			s.erase(l);
			for(int i=num+1;i<last;i++)
			{
				auto it=s.upper_bound(r);
				it--;
				int pos=(*it);
				s.erase(pos);
				res[pos]=i;
			}
			num=last;
		}
	}
	return res;
}
//[75,100) pts
//Thank you CCF!Give me 100pts please.
//Let me AC T1 qwq
