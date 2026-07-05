#include "starmap.h"

#include <iostream>
#include <cstring>
#include <cstdio>
#include <vector>
#include <bitset>

using namespace std;

#define popc(x) __builtin_popcount(x)

namespace Exber
{

const int S=505;

int n,m,k,p;
int cnt,idd[S][S],idx[S*S],idy[S*S];
int sta[S*S];

inline void init(int c,int t)
{
	return;
}

namespace sub1
{
	const int MS=192,inf=1e8;
	int cnt,idx[S][S];
	int tot;
	vector<int> vec[MS];
	bitset<MS> a[MS],st[MS];
	int pot[S];
	int val[MS],f[MS][1<<18];
	inline void init()
	{
		tot=0;
		for(int i=0;i<MS;i++) a[i].reset(),st[i].reset();
	}
	inline void ins(bitset<MS> x,vector<int> pot)
	{
		bitset<MS> s;
		s.reset();
		for(int i=MS-1;i>=0;i--)
		{
			if(x[i]==0) continue;
			if(a[i][i]==0)
			{
				vec[tot]=pot;
				a[i]=x,st[i]=s;
				st[i][tot]=1;
				tot++;
				for(int j=0;j<i;j++) if(a[i][j]) a[i]^=a[j],st[i]^=st[j];
				for(int j=i+1;j<MS;j++) if(a[j][i]) a[j]^=a[i],st[j]^=st[i];
				return;
			}
			x^=a[i],s^=st[i];
		}
	}
	void dfs(int u,int ct)
	{
		if(ct==k)
		{
			bitset<MS> tmp;
			tmp.reset();
			for(int i=1;i<=k;i++)
				for(int j=i+1;j<=k;j++)
					tmp[idx[pot[i]][pot[j]]]=1;
			vector<int> vec;
			for(int i=1;i<=k;i++) vec.push_back(pot[i]);
			ins(tmp,vec);
			return;
		}
		if(u==n+1) return;
		pot[ct+1]=u;
		dfs(u+1,ct+1);
		dfs(u+1,ct);
	}
	inline void doit()
	{
		cnt=0;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				idx[i][j]=cnt++;
		init();
		dfs(1,0);
		int tt=0;
		while(a[tt][tt]==0) tt++;
		if(tt==0)
		{
			report(cnt);
			bitset<MS> bs;
			bs.reset();
			for(int i=0;i<cnt;i++) if(!sta[i+1]) bs^=st[i];
			for(int i=0;i<tot;i++) if(bs[i]) invert(vec[i]);
			return;
		}
		int beg=0;
		for(int i=0;i<tt;i++) if(sta[i+1]) beg|=1<<i;
		for(int i=tt;i<cnt;i++)
		{
			val[i]=0;
			for(int j=0;j<tt;j++) if(a[i][j]) val[i]|=1<<j; 
		}
		for(int i=tt-1;i<cnt;i++)
			for(int j=0;j<(1<<tt);j++) f[i][j]=-inf;
		f[tt-1][beg]=0;
		for(int i=tt;i<cnt;i++)
			for(int j=0;j<(1<<tt);j++)
				f[i][j]=max(f[i-1][j]+sta[i+1],f[i-1][j^val[i]]+(sta[i+1]^1));
		int res=-inf,rid=0;
		for(int i=0;i<(1<<tt);i++)
		{
			int pre=f[cnt-1][i]+popc(i);
			if(pre>res) res=pre,rid=i;
		}
		report(res);
		bitset<MS> bs;
		bs.reset();
		for(int i=cnt-1;i>=tt;i--)
			if(f[i-1][rid^val[i]]+(sta[i+1]^1)==f[i][rid])
				bs^=st[i],rid^=val[i];
		for(int i=0;i<tot;i++) if(bs[i]) invert(vec[i]);
	}
}

namespace doit2
{
	inline void doit()
	{
		report(n*(n-1)/2);
		if(k==2)
		{
			for(int i=1;i<=cnt;i++) if(!sta[i]) invert(vector<int>{idx[i],idy[i]});
			return;
		}
	}
}

namespace doit3
{
	inline void doit()
	{
		for(int i=n;i<=cnt;i++) if(!sta[i]) sta[idx[i]-1]^=1,sta[idy[i]-1]^=1;
		int c0=0;
		for(int i=2;i<=n;i++) c0+=(sta[i-1]==0);
		report(cnt-(n-1)+(n-1-c0)+(c0/2));
		if(k==3)
		{
			for(int i=n;i<=cnt;i++) if(!sta[i]) invert(vector<int>{1,idx[i],idy[i]});
			int lst=-1;
			for(int i=2;i<=n;i++)
			{
				if(sta[i-1]!=0) continue;
				if(lst!=-1) invert(vector<int>{1,lst,i}),lst=-1;
				else lst=i;
			}
		}
	}
}

namespace doit4
{
	inline void doit()
	{
		for(int i=2;i<=cnt;i++) if(!sta[i]) sta[1]^=1;
		report(cnt-1+sta[1]);
	}
}

namespace doit5
{
	inline void doit()
	{
		for(int i=n+1;i<=cnt;i++)
			if(!sta[i])
				sta[i]^=1,sta[n]^=1,sta[1]^=1,sta[2]^=1,sta[idx[i]-1]^=1,sta[idy[i]-1]^=1;
		int c0=0;
		for(int i=3;i<=n-1;i++) c0+=(sta[i]==0);
		int tot=0;
		for(int i=1;i<=cnt;i++) tot+=sta[i];
		int ans=0;
		for(int ct=0;ct<=cnt-n;ct++)
		{
			int pre=tot,s1=1-sta[1],s2=1-sta[2];
			if(ct&1)
			{
				pre-=sta[n]+sta[1]+sta[2];
				pre+=(1-sta[n])+(1-sta[1])+(1-sta[2]); 
				s1^=1,s2^=1;
			}
			int t0=s1+s2+c0;
			if(s1&&s2&&c0==0) t0--;
			t0/=2;
			if(t0<ct) continue;
			ans=max(ans,pre+min(t0,ct));
		}
		report(ans);
	}
}

void starmap(int _n,int _m,int _k,int _p,vector<int> _u,vector<int> _v)
{
	n=_n,m=_m,k=_k,p=_p;
	cnt=0;
	for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
		{
			cnt++;
			idx[cnt]=i,idy[cnt]=j;
			idd[i][j]=cnt;
		}
	memset(sta,0,sizeof(sta));
	for(int i=0;i<m;i++) sta[idd[_u[i]][_v[i]]]=1;
	if(n<=18) return sub1::doit(),void();
	if(k%4==2) doit2::doit();
	if(k%4==3) doit3::doit();
	if(k%4==0) doit4::doit();
	if(k%4==1) doit5::doit();
}

}

void init(int c, int t) {
	Exber::init(c,t);
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    Exber::starmap(n,m,k,p,u,v);
    return;
}
