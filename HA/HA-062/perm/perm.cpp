#include "perm.h"
#include<bits/stdc++.h>
#define pb push_back
using namespace std;
int C,T;
void init(int c,int t){C=c;T=t;}
namespace case1
{
	const int N=12;
	int g[N][N];
	set<int> s;
	int n;
	vector<int> solve()
	{
		vector<int> res(n);res.clear();
		for(int l=0;l<n;l++) for(int r=l;r<n;r++) g[l][r]=query(l,r);
		int zpos=0;
		for(int i=0;i<n;i++) if(g[i][i]) zpos=i;
		for(int i=0;i<n;i++) res.pb(i);
		do
		{
			if(res[zpos]) continue;
			bool flag=1;
			for(int l=0;l<n&&flag;l++)
			{
				s.clear();for(int i=0;i<=n;i++) s.insert(i);
				for(int r=l;r<n;r++)
				{
					s.erase(res[r]);
					if((*s.begin())!=g[l][r])
					{
						flag=0;
						break;
					}
				}
			}
			if(flag) return res;
		}
		while(next_permutation(res.begin(),res.end()));
	}
}
namespace case2
{
	int n;
	const int N=30010;
	int g[N];
	int s[N],top=0;
    vector<int> solve()
	{
		vector<int> res(n);res.clear();
		while(top) s[top--]=0;
		g[0]=1;for(int i=1;i<n;i++) g[i]=query(0,i);
		int last=0,lastpos=0;res[0]=0;
		for(int i=1;i<n;i++)
		{
			if(g[i]!=last+1)
			{
				res[i]=last+1;
				for(int j=lastpos+1;j<i;j++) s[++top]=j;
				for(int j=res[i]+1;j<g[i];j++) res[s[top--]]=j;
				last=g[i]-1;lastpos=i;
			}
		}
		return res;
	}
}
namespace case3
{
	#define pir pair<int,int>
	#define fi first
	#define se second
	#define mp make_pair
	int n;
	map<pir,int> mapp;
	vector<int> solve()
	{
		mapp.clear();mapp[mp(0,n-1)]=n;
		vector<int> res(n);res.clear();
		int l=0,r=n-1,mid;
		while(l<r)
		{
			mid=(l+r)>>1;
			if(mapp[mp(l,mid)]=query(l,mid)) r=mid;
			else l=mid+1;
		}
		r=l;res[l]=0;
		int now=1;
		while(l!=0&&r!=n-1)
		{
			if(mapp.count(mp(l-1,r)))
			{
				if(mapp[mp(l-1,r)]==r-(l-1)+1) res[--l]=now;
				else res[++r]=now;
				now++;
				continue;
			}
			if(mapp.count(mp(l,r+1)))
			{
				if(mapp[mp(l,r+1)]==(r+1)-l+1) res[++r]=now;
				else res[--l]=now;
				now++;
				continue;
			}
			if(query(l-1,r)==r-(l-1)+1) res[--l]=now;
			else res[++r]=now;
			now++;
		}
		if(l==0) for(int i=r+1;i<n;i++) res[i]=now++;
		if(r==n-1) for(int i=l-1;i>=0;i--) res[i]=now++;
		return res;
	}
}
namespace case4
{
	int n;
	const int N=30010;
	int s[N],top;
	map<pir,int> mapp;
	vector<int> solve()
	{
		vector<int> res(n);res.clear();
		while(top) s[top--]=0;
		mapp.clear();mapp[mp(0,n-1)]=n;
		int l=0,r=n-1,mid;
		while(l<r)
		{
			mid=(l+r)>>1;
			if(mapp[mp(l,mid)]=query(l,mid)) r=mid;
			else l=mid+1;
		}
		r=l;res[l]=0;
		int last=0;
		while(l!=0||r!=n-1)
		{
			int tmp;
			if(l!=0)
			{
				if(mapp.count(mp(0,r))==0) mapp[mp(0,r)]=query(0,r);
				tmp=mapp[mp(0,r)];
			}
			if(l!=0&&tmp!=last+1)
			{
				int L=0,R=l-1;
				while(L<R)
				{
					mid=(L+R+1)/2;
					if(mapp.count(mp(mid,r))==0) mapp[mp(mid,r)]=query(mid,r);
					if(mapp[mp(mid,r)]!=last+1) L=mid;
					else R=mid-1;
				}
				res[L]=last+1;
				for(int i=l-1;i>L;i--) s[++top]=i;
				if(mapp.count(mp(L,r))==0) mapp[mp(L,r)]=r-L+1;
				for(int i=res[L]+1;i<mapp[mp(L,r)];i++) res[s[top--]]=i;
				last=mapp[mp(L,r)]-1;
				l=L;
			}
			else
			{
				int L=r+1,R=n-1;
				while(L<R)
				{
					mid=(L+R)/2;
					if(mapp.count(mp(l,mid))==0) mapp[mp(l,mid)]=query(l,mid);
					if(mapp[mp(l,mid)]!=last+1) R=mid;
					else L=mid+1;
				}
				res[L]=last+1;
				for(int i=r+1;i<L;i++) s[++top]=i;
				if(mapp.count(mp(l,L))==0) mapp[mp(l,L)]=L-l;
				for(int i=res[L]+1;i<mapp[mp(l,L)];i++) res[s[top--]]=i;
				last=mapp[mp(l,L)]-1;
				r=R;
			}
		}
		for(int i=last+1;i<n;i++) res[s[top--]]=i;
		return res;
	}
}
vector<int> perm(int n)
{
//	if(C<=3)
//	{
//		case1::n=n;
//		return case1::solve();
//	}
	if(C>=9&&C<=10)
	{
		case2::n=n;
		return case2::solve();
	}
	else if(C>=11&&C<=12)
	{
		case3::n=n;
		return case3::solve();
	}
	else
	{
		case4::n=n;
		return case4::solve();
	}
}
