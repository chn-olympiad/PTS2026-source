#include "perm.h"
#include<cstring>
#include<iostream>
void init(int c, int t) {
    return;
}
	
std::vector<int> perm(int n) {
	std::vector<int> ans;
	int pl,pr;
	bool vis2[30005];
	int an[30005];
	memset(vis2,false,sizeof(vis2));
	memset(an,0xcf,sizeof(an));
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)/2;
		if(query(l,mid)!=0)
		{
			r=mid;
		}
		else
		{
			l=mid+1;
		}
	}
	an[l]=0;vis2[0]=true;
	pl=pr=l;
	l=0,r=n-1;
	while(l<pl||r>pr)
	{
		if(query(l,pr)>query(pl,r))
		{
			std::pair<int,int> x;
			l=0,r=pl-1;
			if(l==r)x=std::make_pair(l,query(l,pr)-1);
			while(l<r)
			{
				int mid=(l+r)/2;
				int a,b;
				if(pl<l&&pr>r)break;
				if(pr<l)
				{
					a=query(pl,mid);
					b=query(pl,r);
				}
				else
				{
					a=query(l,pr);
					b=query(mid+1,pr);
				}
				if(a>b)
				{
					if(l==mid)
					{
						x=std::make_pair(l,a-1);
						break;
					}
					r=mid;
				}
				else
				{
					if(r==mid+1)
					{
						x=std::make_pair(r,b-1);
						break;
					}
					l=mid+1;
				}
			}
			if(x.first!=-1)
			{
				an[x.first]=x.second;
				vis2[x.second]=true;
				pl=x.first;
			}
		}
		else
		{
			std::pair<int,int> x;
			l=pr+1,r=n-1;
			if(l==r)x=std::make_pair(l,query(pl,r)-1);
			while(l<r)
			{
				int mid=(l+r)/2;
				int a,b;
				if(pl<l&&pr>r)break;
				if(pr<l)
				{
					a=query(pl,mid);
					b=query(pl,r);
				}
				else
				{
					a=query(l,pr);
					b=query(mid+1,pr);
				}
				if(a>b)
				{
					if(l==mid)
					{
						x=std::make_pair(l,a-1);
						break;
					}
					r=mid;
				}
				else
				{
					if(r==mid+1)
					{
						x=std::make_pair(r,b-1);
						break;
					}
					l=mid+1;
				}
			}
			if(x.first!=-1)
			{
				an[x.first]=x.second;
				vis2[x.second]=true;
				pr=x.first;
			}
		}
		l=0,r=n-1;
	}
	int j=1;
	for(int i=0;i<n;i++)
	{
		if(an[i]>=0)ans.push_back(an[i]);
		else
		{
			while(vis2[j])j++;
			ans.push_back(j);
			vis2[j]=true;
		}
	}
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
'/home/noi/AH-116/perm/perm' 
0 1
6
4 3 2 5 0 1
jiu jiu hai zi
55555555555555
* QAQ QAQ QAQ :(   QAQ   ):
 * */
