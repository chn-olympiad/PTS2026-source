#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MXN=30005;
void init(int c, int t) {
    return;
}
int n,l,r,pos[MXN],nx[MXN],now;
vector<int>perm(int n){
    l=0,r=n-1;
    memset(pos,0xff,sizeof(pos[0])*(n+2));
    while(l<r){
    	int mid=(l+r)/2;
    	int res=query(l,mid);
    	if(!res)l=mid+1;
    	else r=mid;
	}
	pos[0]=l;
	now=1;
	for(int i=0;i<n;i++)nx[i]=i+1;
	while(now<n){
		if(pos[now]!=-1){
			l=pos[now];
			now=nx[now];
			continue;
		}
		int res=query(0,r);
		if(res>now){
			int L=0,R=l-1;
			while(L<R){
				int mid=(L+R+1)/2;
				int res=query(mid,r);
				if(res>now)L=mid;
				else R=mid-1;
			}
			l=L;
			pos[now]=l;
			now=query(l,r);
		}else{
			int L=r+1,R=n-1;
			while(L<R){
				int mid=(L+R)/2;
				int res=query(l,mid);
				if(res>now)R=mid;
				else L=mid+1;
			}
			r=L;
			pos[now]=r;
			now=query(l,r);
		}
	}
	vector<int>ans(n,-1);
	set<int>st;
	for(int i=0;i<n;i++){
		if(pos[i]!=-1)ans[pos[i]]=i;
		else st.insert(i);
	}
	int pre[n]={},nxt[n]={};
	for(int i=1;i<n;i++){
		if(ans[i-1]!=-1)pre[i]=ans[i-1];
		else pre[i]=pre[i-1];
	}
	for(int i=n-2;i>=0;i--){
		if(ans[i+1]!=-1)nxt[i]=ans[i+1];
		else nxt[i]=nxt[i+1];
	}
	for(int i=0;i<n;i++){
		if(ans[i]==-1){
			auto ptr=st.lower_bound(max(pre[i],nxt[i])+1);
			pos[*ptr]=i;
			ans[i]=*ptr;
			st.erase(ptr);
		}
	}
	return ans;
}
