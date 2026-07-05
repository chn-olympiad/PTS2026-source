#include<bits/stdc++.h>
#include "perm.h"
#define ll long long 
#define endl putchar('\n')
#define ygkg putchar(' ')
//constexpr ll mod=998244353;
//constexpr ll inf=1e16;
using namespace std;
ll cid,T; 
void init(int c, int t) 
{
	cid=c,T=t;
    return;
}
ll m,r[3015],l[3015],cnt[3015];
ll nx[3015],hd,ed;
std::vector<int> perm(int n)
{
	m=n;
	hd=ed=0;
	for(ll i=0;i<=m;++i) l[i]=r[i]=cnt[i]=-1,nx[i]=0;
	l[m]=r[1]=m;
	ll id=1;
    for(ll i=2;i<=m;++i)
    {
		if(r[i]==-1) r[i]=query((int)i-1,(int)m-1);
    	if(!r[i]) break;
    	id=i;
	}
	for(ll i=m-1;i>=id;--i)
		if(l[i]==-1) l[i]=query((int)0,(int)i-1);
	cnt[id]=0;
	for(ll k=1,L=id,R=id;k<m;++k)
	{
		if(l[R]>k&&r[L]>k)
		{
			cnt[hd]=k;
			ll HD=hd;
			hd=nx[hd],nx[HD]=0;//
			if(hd==0) ed=0;
			continue;
		}
		if(l[R]>k)
		{
			while(r[L-1]<=k)
			{
				--L;
				nx[L]=hd,hd=L;//
				if(ed==0) ed=hd;
			}
			cnt[--L]=k;
		}
		else
		{
			while(l[R+1]<=k)
			{
				++R;
				if(ed==0) hd=ed=R;
				else nx[ed]=R,ed=R;//
			}
			cnt[++R]=k;
		}
	}
	std::vector<int> ans;
//	for(ll i=1;i<=m;++i) cout<<l[i]<<" "<<r[i]<<" "<<cnt[i]<<"\n";
	for(ll i=1;i<=m;++i) ans.push_back((int)cnt[i]);
    return ans;
}
