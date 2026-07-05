#include "perm.h"
#include<bits/stdc++.h>
#define LL int
#define pll pair<LL,LL>
#define mkp(x,y) make_pair(x,y)
#define rep(i,a,b,g) for(LL i=a;i<=b;i+=g)
#define repn(i,a,b,g) for(LL i=a;i<b;i+=g)
using namespace std;
void init(int c,int t)
{
    return;
}
LL p[30010];
short f[30001][30001];
vector<pll>a;
LL qu(LL l,LL r)
{
	if(!f[l][r])
	{
		f[l][r]=query(l,r)+1;
		a.push_back(mkp(l,r));
	}
	return f[l][r]-1;
}
std::vector<int> perm(int n)
{
	LL l,r,mid,L,R;
	//l,r:qun wen qu jian
	//L,R:[0,i] qu jian
	vector<int>ve(n);
	repn(i,0,n,1)ve[i]=-1;
	l=0;
	r=n-1;
	while(l+1<r)
	{
		mid=l+r>>1;
		if(!qu(l,mid))l=mid;
		else r=mid;
	}
	p[0]=r;
	L=R=r;
	
	l=p[0];
	r=n-1;
	while(l+1<r)
	{
		mid=l+r>>1;
		if(qu(p[0],mid)<=1)l=mid;
		else r=mid;
	}
	if(qu(p[0],r)>1)p[1]=r;
	else
	{
		l=0;
		r=p[0];
		while(l+1<r)
		{
			mid=l+r>>1;
			if(qu(mid,p[0])<=1)r=mid;
			else l=mid;
		}
		p[1]=l;
	}
	L=min(p[0],p[1]);
	R=max(p[0],p[1]);
	ve[p[0]]=0;
	ve[p[1]]=1;
	
	repn(i,2,n,1)
	{
		if(qu(L,R)>i)
		{
			rep(j,L,R,1)
			{
				if(ve[j]==-1)
				{
					ve[j]=i;
					p[i]=j;
					break;
				}
			}
		}
		else
		{
			l=0;
			r=L;
			while(l+1<r)
			{
				mid=l+r>>1;
				if(qu(mid,R)>i)l=mid;
				else r=mid;
			}
			if(qu(l,R)>i)p[i]=l;
			else
			{
				l=R;
				r=n-1;
				while(l+1<r)
				{
					mid=l+r>>1;
					if(qu(L,mid)<=i)l=mid;
					else r=mid;
				}
				p[i]=r;
			}
		}
		ve[p[i]]=i;
		L=min(L,p[i]);
		R=max(R,p[i]);
	}
	for(pll i:a)
	{
		f[i.first][i.second]=0;
	}
	return ve;
}
/*
0 1
100
56 8 61 15 19 14 52 12 65 86 16 2 48 64 89 26 96 20 1 95 44 4 58 22 24 45 94 29 50 49 70 38 93 33 43 72 40 75 69 54 46 39 76 66 10 83 85 6 88 42 62 23 60 91 71 18 0 59 31 78 51 80 92 13 30 5 97 25 41 77 57 81 47 67 55 21 37 98 36 7 73 90 3 34 84 28 87 35 32 99 74 82 53 11 17 68 9 27 79 63
*/
