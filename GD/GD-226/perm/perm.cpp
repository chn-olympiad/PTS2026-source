#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=1e5+10;

int query(int l, int r);

void init(int c, int t)
{
	return;
}

struct SGT{
	#define ls (bh<<1)
	#define rs ((bh<<1)|1)
	int mx[N<<2],mxp[N<<2];
	void pushup(int bh)
	{
		mx[bh]=max(mx[ls],mx[rs]);
		mxp[bh]=mx[ls]==mx[bh]?mxp[ls]:mxp[rs];
	}
	void build(int l,int r,int bh)
	{
		if(l==r)
		{
			mx[bh]=0,mxp[bh]=l;
			return;
		}
		int mid=(l+r)>>1;
		build(l,mid,ls);
		build(mid+1,r,rs);
		pushup(bh);
	}
	void update(int l,int r,int bh,int x,int z)
	{
		if(x<l || x>r) return;
		if(l==r)
		{
			mx[bh]=z;
			return;
		}
		int mid=(l+r)>>1;
		update(l,mid,ls,x,z);
		update(mid+1,r,rs,x,z);
		pushup(bh);
	}
	void query(int l,int r,int bh,int x,int y,int & Mx,int & Mxp)
	{
		if(x>r || y<l) return;
		if(l>=x && r<=y)
		{
			if(mx[bh]>Mx)
			{
				Mx=mx[bh];
				Mxp=mxp[bh];
			}
			return;
		}
		int mid=(l+r)>>1;
		query(l,mid,ls,x,y,Mx,Mxp);
		query(mid+1,r,rs,x,y,Mx,Mxp);
	}
}seg;

int premn[N],sufmn[N];
int le[N],ri[N];
std::vector<int> perm(int n)
{
//	cerr<<"in: ";
	for(int i=0;i<n;i++) premn[i]=sufmn[i]=0;
	int pos=n-1;
	for(int i=0;i<n-1;i++)
	{
		premn[i]=query(i+1,n-1);
		if(premn[i]==0)
		{
			pos=i;
			break;
		}
	}
	//get premn
	for(int i=n-1;i>pos;i--)
	{
		sufmn[i]=query(0,i-1);
		if(sufmn[i]==0)
		{
			break;
		}
	}
	//get sufmn
	for(int i=0;i<n;i++) le[i]=0,ri[i]=n-1;
	int pr=0;
//	for(int i=0;i<n;i++) cerr<<premn[i]<<" ";cerr<<"\n";
//	for(int i=0;i<n;i++) cerr<<sufmn[i]<<" ";cerr<<"\n";
	le[premn[0]]=ri[premn[0]]=0;
	le[sufmn[n-1]]=ri[sufmn[n-1]]=n-1;
	for(int i=0;i<n-1;i++)
	{
		if(premn[i]!=premn[pr])
		{
			int v=premn[i],v1=premn[pr];
			le[v]=ri[v]=i;
			for(int j=v+1;j<v1;j++)
			{
				le[j]=max(le[j],i+1);
			}
			pr=i;
		}
	}
	pr=n-1;
	for(int i=n-1;i>=0;i--)
	{
		if(sufmn[i]!=sufmn[pr])
		{
			int v=sufmn[i],v1=sufmn[pr];
			le[v]=ri[v]=i;
			for(int j=v+1;j<v1;j++)
			{
				ri[j]=min(ri[j],i-1);
			}
			pr=i;
		}
	}
	seg.build(0,n-1,1);
	vector<int> res;
	res.resize(n);
//	cerr<<"mid: "<<n<<"\n";
	for(int i=0;i<n;i++)
	{
		int mx=-1,mxp=0;
		seg.query(0,n-1,1,le[i],ri[i],mx,mxp);
//		cerr<<i<<" "<<le[i]<<" "<<ri[i]<<" "<<mx<<" "<<mxp<<"\n";
		res[mxp]=i;
		seg.update(0,n-1,1,mxp,-1);
	}
//	for(int i=0;i<n;i++)
//	{
//		cerr<<res[i]<<" ";
//	}
//	cerr<<"\n";
	return res;
}
//premx=sufmn,sufmx=premn
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
g++ maker.cpp -o maker -std=gnu++14 -O2 -static
.\maker
.\perm
*/
