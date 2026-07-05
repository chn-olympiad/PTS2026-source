#include<bits/stdc++.h>
#include "perm.h"
#define rg register int
#define fo(i,l,r) for(rg i=(l);i<=(r);i++)
#define dfo(i,r,l) for(rg i=(r);i>=(l);i--)
#define fe(i,x) for(rg i=hd[x];i;i=nex[i])
#define frein freopen("in.txt","r",stdin)
#define freout freopen("out.txt","w",stdout)
#define fre(p) freopen(#p".in","r",stdin),freopen(#p".out","w",stdout)
#define vi vector<int>
#define eb emplace_back
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
#define db double
#define i8 __int128
#define ll long long
#define ull unsigned long long
using namespace std;
#define qry(l,r) query(l-1,r-1)
#define mid ((l+r)>>1)
const int N=3e4+5;
int Id;
void init(int C,int T)
{
	Id=C;
}
vi Perm(int n)
{
	int l=1,r=n,p,a[N];vi ans;
	while(l<=r)
	{
		if(qry(1,mid)>0)p=mid,r=mid-1;
		else l=mid+1;
	}
	l=r=p,a[p]=0;
	int ql[N],cl=0,qr[N],cr=0,v=0,t,x,y,tl,tr;
	while(v<n-1)
	{
//		cout<<l<<" "<<r<<" "<<v<<"\n";
		tl=l,tr=r;
		if(qry(1,r)==v+1)
		{
			while((t=qry(l,++r))==v+1);
			a[r]=v+1,t--;
			fo(i,tr+1,r-1)qr[++cr]=i;
			fo(i,v+2,t)
			{
				if(cr==0)a[ql[cl--]]=i;
				else a[qr[cr--]]=i;
			}
			v=t;
		}else{
			while((t=qry(--l,r))==v+1);
			a[l]=v+1,t--;
			fo(i,l+1,tl-1)ql[++cl]=i;
			fo(i,v+2,t)
			{
				if(cl==0)a[qr[cr--]]=i;
				else a[ql[cl--]]=i;
			}
			v=t;
		}
	}
//	fo(i,1,n)cout<<a[i]<<" ";cout<<"\n";
	fo(i,1,n)ans.eb(a[i]);
	return ans;
}
vi A(int n)
{
	int a[N],t,v=0,q[N],c=0;vi ans;
	a[1]=0;
	fo(i,2,n)
	{
		t=qry(1,i),q[++c]=i;
		if(t!=v+1)
		{
			fo(i,v+1,t-1)a[q[c--]]=i;
			v=t-1;
		}
	}
	fo(i,1,n)ans.eb(a[i]);
	return ans;
}
vi B(int n)
{
	int l=1,r=n,p,a[N];vi ans;
	while(l<=r)
	{
		if(qry(1,mid)>0)p=mid,r=mid-1;
		else l=mid+1;
	}
	l=r=p,a[p]=0;
	fo(i,1,n-1)
	{
		if(l>1&&qry(l-1,r)>i)
		{
			a[--l]=i;
		}else{
			a[++r]=i;
		}
	}
	fo(i,1,n)ans.eb(a[i]);
	return ans;
}
vi C(int n)
{
	int l=1,r=n,p,a[N];vi ans;
	while(l<=r)
	{
		if(qry(1,mid)>0)p=mid,r=mid-1;
		else l=mid+1;
	}
	l=r=p,a[p]=0;
	int ql[N],cl=0,qr[N],cr=0,v=0,t,x,y,tl,tr;
	int le,ri,md,tt;
	while(v<n-1)
	{
//		cout<<l<<" "<<r<<" "<<v<<"\n";
		tl=l,tr=r;
		if(qry(1,r)==v+1)
		{
			le=r+1,ri=n;
			while(le<=ri)
			{
				md=(le+ri)>>1;
				if((tt=qry(l,md))==v+1)le=md+1;
				else t=tt,r=md,ri=md-1;
			}
			a[r]=v+1,t--;
			fo(i,tr+1,r-1)qr[++cr]=i;
			fo(i,v+2,t)
			{
				if(cr==0)a[ql[cl--]]=i;
				else a[qr[cr--]]=i;
			}
			v=t;
		}else{
			le=1,ri=l-1;
			while(le<=ri)
			{
				md=(le+ri)>>1;
				if((tt=qry(md,r))==v+1)ri=md-1;
				else t=tt,l=md,le=md+1;
			}
			a[l]=v+1,t--;
			fo(i,l+1,tl-1)ql[++cl]=i;
			fo(i,v+2,t)
			{
				if(cl==0)a[qr[cr--]]=i;
				else a[ql[cl--]]=i;
			}
			v=t;
		}
	}
//	fo(i,1,n)cout<<a[i]<<" ";cout<<"\n";
	fo(i,1,n)ans.eb(a[i]);
	return ans;
}
vi perm(int n)
{
	if(9<=Id&&Id<=10)return A(n);
	if(11<=Id&&Id<=12)return B(n);
	if(13<=Id&&Id<=14)return C(n);
	return Perm(n);
}

























