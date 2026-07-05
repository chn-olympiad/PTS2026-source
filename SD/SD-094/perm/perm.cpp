#include "perm.h"

void init(int c, int t) {
    return;
}
vector<int> p;
int ed;
void dfs(int L,int R,int x,int n,int mex,int pos0){
	int l=0,r=L-1,pos=-1,nowmex=0;
	while(l<=r){
		int mid=(l+r)>>1;
		int now=query(mid,R);
		if(now>mex){
			l=mid+1;nowmex=now;
			pos=mid;
		}
		else r=mid-1;
	}
	if(pos!=-1){
		p[pos]=mex;
		int cnt=mex;ed=mex;
		for(int i=pos+1;i<=R-1;i++){
			if(!p[i]&&i!=pos0) if(cnt<nowmex-1) p[i]=++cnt,ed++;
		}
		dfs(pos,R,pos,n,nowmex,pos0);
		return;
	}
	l=R+1,r=n-1;
	while(l<=r){
		int mid=(l+r)>>1;
		int now=query(L,mid);
		if(now>mex){
			r=mid-1;nowmex=now;
			pos=mid;
		}
		else l=mid+1;
	}
	if(pos!=-1){
		p[pos]=mex;
		int cnt=mex;ed=mex;
		for(int i=L+1;i<=pos-1;i++){
			if(!p[i]&&i!=pos0) if(cnt<nowmex-1) p[i]=++cnt,ed++;
		}
		dfs(L,pos,pos,n,nowmex,pos0);
		return;
	}
}
std::vector<int> perm(int n) {
	p.clear();p.resize(n);ed=0;
	int l=0,r=n-1,pos=0;
	while(l<=r){
		int mid=(l+r)>>1;
		if(query(0,mid)!=0){
			pos=mid;
			r=mid-1;
		}
		else l=mid+1;
	}
	p[pos]=0;
	dfs(pos,pos,pos,n,1,pos);
	for(int i=0;i<n;i++)
		if(i!=pos&&!p[i]) p[i]=++ed;
	return p;
}
