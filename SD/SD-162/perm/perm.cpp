#include "perm.h"
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
typedef unsigned long long ull;
typedef long long ll;

void init(int c0,int T0)
{
	ull c=(ull)c0,T=(ull)T0;
}
std::vector<ull> v[2],ps,res;
ull qry(ull l,ull r)
{
	if(l>=r) return 0;
	--r;
	return query(l,r);
}
std::vector<ull> permu(ull n)
{
	ps=res=std::vector<ull>(n,0);
	v[0]=v[1]=std::vector<ull>(n+1,0);
	v[1][0]=n;
	v[0][n]=n;
	ull l=1,r;
	while(l<n)
	{
		v[1][l]=qry(l,n);
		if(v[1][l]==0) break;
		++l;
	}
	r=l--;
	res[l]=0;ps[0]=l;
	for(ull i(ps[0]+1);i<n;++i) v[0][i]=qry(0,i);
	std::queue<ull> mess;
	for(ull i(1);i<n;++i)
	{
		if(v[0][r]>i&&v[1][l]>i)
		{
			if(mess.empty())
			{
				mess.push(0);
//				fputs("#",stderr);
//				exit(-1);
//				return std::vector<ull>(n,0);
			}
			ps[i]=mess.front();
			res[mess.front()]=i; 
			mess.pop();
			continue;
		}
		ull t;
		if(v[0][r]>i)
		{
			ull lf=0,rt=l,mid;
			while(rt>lf+1)
			{
				ull mid=(lf+rt)>>1;
				if(v[1][mid]>i) lf=mid;
				else rt=mid;
			}
			for(ull i(rt);i<l;++i) mess.push(i);
			t=lf;l=lf;
		}
		else
		{
			ull lf=r,rt=n,mid;
			while(rt>lf+1)
			{
				ull mid=(lf+rt)>>1;
				if(v[0][mid]>i) rt=mid;
				else lf=mid;
			}
			for(ull i(r);i<lf;++i) mess.push(i);
			t=lf;r=rt;
		}
		ps[i]=t,res[t]=i;
	}
	return res;
}
std::vector<int> perm(int n)
{
	std::vector<ull> res=permu((ull)n);
	std::vector<int> rint;
	for(ull v:res) rint.push_back((int)v);
	return rint;
}
/*
binary search!!
only use q[0,x) & q[x,n) => 2n
i appeared in [x,n) <=> i disappeared in [0,x) => n?
wrong!
ps[0] split it to 2 part: [0,(ps0,n)), [[0,ps0],n)
n-ps0-1+ps0+1=n
n+logn
not binary-search, but ps0 check each!! => only 1 is not limited query!!!!!
1+n-ps0-1+ps0+1=n+1
[0,n) is always n
[0,[ps0,n-1)) + [[1,ps0],n) + [ps0+1,n)
n-1-ps0+ps0+1=n
amz!!!!!
oi!!!!!!!!!

*/
