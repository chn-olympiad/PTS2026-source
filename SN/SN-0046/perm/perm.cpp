#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define PII pair<int,int>
using namespace std;

template<typename T1,typename T2>
inline void MAX(T1 &a,T2 b) {a=a>b?a:b;}
template<typename T1,typename T2>
inline void MIN(T1 &a,T2 b) {a=a<b?a:b;}

const int N=3e4+10;

vector<int> res;
set<int> ko;
int n,c;

void init(int CC,int t)
{
	c=CC;
}

void solve(int l,int r,int now,int to,int z)
{
	if (ko.empty()) return;
	if (c>=11 && c<=12)
	{
		if (l && query(l-1,r)>to) 
		{
			res[l-1]=to; to++;
			ko.erase(l-1); solve(l-1,r,now,to,z);
		}
		else 
		{
			res[r+1]=to; to++;
			ko.erase(r+1); solve(l,r+1,now,to,z);
		}
		return;
	}
	if (!l && !z) {solve(l,r,now,to,1); return;}
	
	if (z)
	{
		for (int i=r+1;i<n;i++)
		{
			int v=query(l,i);
			if (v>to)
			{
				res[i]=now++; to=v;
				ko.erase(i);
				while (now<to) 
				{
					auto it=ko.lower_bound(l);
					res[*it]=now++; ko.erase(it);
				}
				solve(l,i,now,to,0);
				return;
			}
		}
	}
	
	int val=query(0,r);
	if (val==to) {solve(l,r,now,to,1); return;}
	
	for (int i=l-1;i>=0;i--) 
	{
		int v=query(i,r);
		if (v>to) 
		{
			res[i]=now++; to=v;
			ko.erase(i);
			while (now<to) 
			{
				auto it=ko.lower_bound(i);
				res[*it]=now++; ko.erase(it);
			} 
		}
		if (v==val) 
		{
			solve(i,r,val,val,1);
			return;
		}
	}
	
	
}

std::vector<int> perm(int NN)
{
	n=NN;
	res.clear(); ko.clear();
	for (int i=0;i<n;i++) res.push_back(-1);
	for (int i=0;i<n;i++) ko.insert(i);
	
	int l=0,r=n-1;
	
	if (c<9 || c>10)
	{
		while (l<r)
		{
			int mid=((l+r)>>1);
			if (query(0,mid)) r=mid;
			else l=mid+1;
		}
	}
	
	res[l]=0; ko.erase(l);
	solve(l,l,1,1,0);
	
	return res;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
// 7 5 3 1 0 2 4 6 8

