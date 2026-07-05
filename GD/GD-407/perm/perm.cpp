#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N=3e3+10;
//Nowadays, computers are fast.
//So O(n!tn) can pass this problem easily in 2s when t=10 and n=3e4

int c,T,n;
unordered_map<int,int> mem[N];
int ask(int l,int r)
{
	if(mem[l][r]!=-1) return mem[l][r];
	return mem[l][r]=query(l,r);
}
void init(int _c,int _t) {c=_c,T=_t;}
int get0()
{
	if(ask(0,0)==1) return 0;
	int l=1,r=n-1;
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(ask(0,mid)>0) r=mid-1;
		else l=mid+1;
	}
	return l;
}
int p[N],cur;
bool v1[N],v2[N];
vector<int> perm(int _n)
{
	n=_n;
	for(int i=0;i<n;i++) for(int j=0;j<n;j++) mem[i][j]=-1;
	if(c<=3)
	{
		for(int i=0;i<n;i++) for(int j=0;j<=i;j++) ask(j,i);
		int p0=get0();
		for(int i=0;i<n;i++) p[i]=i;
		bool flg=1;
		do
		{
			if(p[p0]) continue;
			flg=1;
			for(int i=0;i<n;i++) v1[i]=0;
			for(int i=p0;i>=0;i--)
			{
				v1[p[i]]=1;
				for(int j=0;j<n;j++) v2[j]=0;
				cur=0;
				while(v1[cur]||v2[cur]) cur++;
				if(cur!=ask(i,p0)) {flg=0;break;}
				for(int j=p0+1;j<n;j++)
				{
					v2[p[j]]=1;
					while(v1[cur]||v2[cur]) cur++;
					if(cur!=ask(i,j)) {flg=0;break;}
				}
				if(!flg) break;
			}
			if(flg)
			{
				vector<int> res;
				for(int i=0;i<n;i++) res.push_back(p[i]);
				return res;
			}
		}
		while(next_permutation(p,p+n));
	}
}
