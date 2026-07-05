#include "perm.h"
#include<bits/stdc++.h> 
using namespace std;
int c,t;
void init(int C, int T) {
	c=C,t=T;
    return;
}
int l,r,jl;
bool vis[30005];
set<int> s;
vector<int> perm(int n) {
	vector<int> ans(n);
	s.clear();
	for(int i=0;i<n;i++) vis[i]=0,ans[i]=-1,s.insert(i);
	l=jl=0,r=n-1;
	s.insert(-1),s.insert(n);
	if(c!=9&&c!=10){
		while(l<=r){
			int mid=(l+r)>>1;
			if(query(0,mid)>0) r=mid-1,jl=mid;
			else l=mid+1;
		}
	}
	vis[jl]=1,ans[jl]=0,l=r=jl,s.erase(jl);
	for(int Max=1,nxt=0;Max<n;Max=nxt){
		if(l&&(r==n-1||query(0,r)>Max)){
			while(nxt<=Max)
				l--,nxt=query(l,r);
			for(int i=l,j=Max;j<nxt;i=*(s.lower_bound(i)),j++) s.erase(i),ans[i]=j,vis[j]=1; 
		}
		else{
			while(nxt<=Max)
				r++,nxt=query(l,r);
			for(int i=r,j=Max;j<nxt;i=*(--s.lower_bound(i)),j++) s.erase(i),ans[i]=j,vis[j]=1;
		}
	}
    return ans;
}
