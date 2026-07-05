#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N=3e4+5;
int C,T,l,r,lim[N],Log[N];
bool vis[N];
unordered_map<int,int>mp[N];
vector<int>b[N];

void init(int c,int t){
	C=c,T=t;
	Log[0]=-1;
	for(int i=1;i<N;++i)
		Log[i]=Log[i/2]+1;
}

int Query(int l,int r){
	if(mp[l].count(r))return mp[l][r];
	return mp[l][r]=query(l,r);
}

int find0(int n){
	int l=-1,r=n-1;
	while(r-l>1){
		int mid=(l+r)>>1;
		if(Query(0,mid))r=mid;
		else l=mid;
	}
	return r;
}

int findi(int i,int n){
	if(l&&Query(0,r)>=i+1){
		if(Query(l-Log[l],r)>=i+1){
			while(Query(l,r)<i+1)--l;
			return l;
		}
		int L=0,R=l;
		while(R-L>1){
			int mid=(L+R)>>1;
			if(Query(mid,r)>=i+1)L=mid;
			else R=mid;
		}
		l=L;
		return l;
	}
	else{
		if(Query(l,r+Log[n-1-r])>=i+1){
			while(Query(l,r)<i+1)++r;
			return r;
		}
		int L=r,R=n-1;
		while(R-L>1){
			int mid=(L+R)>>1;
			if(Query(l,mid)>=i+1)R=mid;
			else L=mid;
		}
		r=R;
		return r;
	}
}

std::vector<int> perm(int n){
	l=r=0;
	memset(vis,0,sizeof vis);
	vector<int>a(n);
	for(int i=0;i<n;++i){
		a[i]=-1;
		mp[i].clear();
		b[i].clear();
		vis[i]=0;
		lim[i]=0;
	}
	if(C>=9&&C<=10)l=r=0;
	else l=find0(n),r=l;
	a[l]=0;
	vis[0]=1;
	for(int i=1;i<n;++i){
		if((r-l+1>i)&&Query(l,r)>=i+1){
			lim[i]=l;
			continue;
		}
		int tmp=findi(i,n);
		a[tmp]=i;
		vis[i]=1;
	}
	for(int i=0;i<n;++i)if(!vis[i])
		b[lim[i]].push_back(i);
	deque<int>q;
	for(int i=0;i<n;++i){
		for(int k=b[i].size()-1;k>=0;--k)
			q.push_front(b[i][k]);
		if(a[i]==-1){
			a[i]=q.front();
			q.pop_front();
		}
	}
	return a;
}
