#include "perm.h"
#include<bits/stdc++.h>
#define vi vector<int>
#define fr(i,a,b) for(int i=a;i<=b;i++)
using namespace std;
int tid;
void init(int c,int t){tid=c;return;}
vi perm(int n){
	set<int>s;s.clear();
	vector<unordered_map<int,int>>mp;
	mp.clear();mp.resize(n);
	vi res;res.resize(n);
	vi vis;vis.resize(n);
	fr(i,0,n-1)res[i]=-1;
	fr(i,0,n-1)vis[i]=0;
	vi f;f.resize(n);
	fr(i,0,n-1)f[i]=-1;
	int l=1,r=n-1;
	while(l<=r){
		int mid=(l+r)>>1;
		f[mid]=query(0,mid);
		mp[0][mid]=f[mid];
		if(f[mid])r=mid-1;
		else l=mid+1;
	}
	r=l;
	res[r]=0,vis[0]=1;
	if(!mp[0][r])f[r]=mp[0][r]=query(0,r);
	fr(t,1,f[r]-1){
		if(vis[t])continue;
		int L=1,R=l-1,lst;
		while(L<=R){
			int mid=(L+R)>>1;
			lst=query(mid,r);
			mp[mid][r]=lst;
			if(lst>t)L=mid+1;
			else R=mid-1;
		}
		if(!mp[R][r])mp[R][r]=query(R,r);
		fr(i,R+1,l-1)s.insert(i);
		l=R;lst=mp[R][r];
		res[R]=t,vis[t]=1;
		while(t<lst-1){
			int now=*s.begin();
			res[now]=++t,vis[t]=1;
			s.erase(now);
		}
	}
	for(int t=f[r],p=r+1;t<n;t++){
		if(vis[t])continue;
		if(mp[0][r]==0)mp[0][r]=query(0,r);
		if(mp[0][r]==t){
			p=max(p,r+1);
			while(p<n&&mp[0][p]<t+1)p++;
			int L=r+1,R=p-1,lst;
			while(L<=R){
				int mid=(L+R)>>1;
				lst=mp[l][mid]=query(l,mid);
				if(lst>t)R=mid-1;
				else L=mid+1;
			}fr(i,r+1,L-1)s.insert(i);
			if(!mp[l][L])mp[l][L]=query(l,L);
			r=L;lst=mp[l][L];
			res[L]=t,vis[t]=1;
			while(t<lst-1){
				int now=*s.begin();
				res[now]=++t,vis[t]=1;
				s.erase(now);
			}
		}else{
			int L=1,R=l-1,lst;
			while(L<=R){
				int mid=(L+R)>>1;
				lst=mp[mid][r]=query(mid,r);
				if(lst>t)L=mid+1;
				else R=mid-1;
			}
			fr(i,R+1,l-1)s.insert(i);
			if(!mp[R][r])mp[R][r]=query(R,r);
			l=R;lst=mp[R][r];
			res[R]=t,vis[t]=1;
			while(t<lst-1){
				int now=*s.begin();
				res[now]=++t,vis[t]=1;
				s.erase(now);
			}
		}
	}
	for(int i=0,j=0;i<n;i++){
		if(res[i]>-1)continue;
		while(j<n&&!vis[j])j++;
		res[i]=j++;
	}
	return res;
}
