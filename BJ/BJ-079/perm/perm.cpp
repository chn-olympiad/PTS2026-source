#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
using PII=pair<int,int>;
void init(int c,int t){return;}
const int N=30005;
int pre[N],suf[N],p[N],mp[N],l[N],r[N];
vector<int> perm(int n){
int pre[N],suf[N],p[N],mp[N],l[N],r[N];
	memset(pre,0,sizeof(pre)),memset(suf,0,sizeof(suf));
	memset(p,0xff,sizeof(p)),memset(mp,0xff,sizeof(mp));
	for(int i=0;i<=n;i++)	l[i]=0,r[i]=n;
	int x=n-2;
	while(~x){
		pre[x]=query(0,x);
		if(!pre[x])	break;
		x--;
	}
	x++,mp[p[x]=0]=x;
	for(int i=1;i<=x;i++)	suf[i]=query(i,n-1);
	for(int i=0;i<pre[x];i++)	r[i]=min(r[i],x-1);
	for(int i=0;i<suf[x];i++)	l[i]=max(l[i],x+1);
	pre[n-1]=suf[0]=n;
	for(int i=x+1;i<n;i++)if(pre[i]!=pre[i-1]){
		mp[p[i]=pre[i-1]]=i;
		for(int j=pre[i-1]+1;j<pre[i];j++)	r[j]=min(r[j],i-1);
	}
	for(int i=x-1;~i;i--)if(suf[i]!=suf[i+1]){
		mp[p[i]=suf[i+1]]=i;
		for(int j=suf[i+1]+1;j<suf[i];j++)	l[j]=max(l[j],i+1);
	}
	set<int> s;
	for(int i=0;i<n;i++)if(p[i]==-1)s.insert(i);
	for(int i=0;i<n;i++)if(mp[i]==-1){
		int pos=(*s.lower_bound(l[i]));
		assert(pos<=r[i]);
		s.erase(pos),mp[p[pos]=i]=pos;
	}
	vector<int> ans(n);
	for(int i=0;i<n;i++)	ans[i]=p[i];
	return ans;
}
