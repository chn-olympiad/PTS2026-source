#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c,int t){
    return;
}

const int N=3e4;

int nx;

int qry(int l,int r){
	return query(l-1,r-1);
}

int gmin(int l,int r){
	if(l==1 && r==nx){
		return 0;
	}
	if(l==1){
		return qry(r+1,nx);
	}
	if(r==nx){
		return qry(1,l-1);
	}
	return -1;
}

int a[N+5];
int lim[N+5];
int fg[N+5];
int seq[N+5],ln;

bool cmp(int x,int y){
	return lim[x]<lim[y];
}

std::vector<int> perm(int n){
	nx=n;
	for(int i=1;i<=n;++i){
		a[i]=-1;
		lim[i]=-1;
	}
	for(int i=0;i<n;++i){
		fg[i]=0;
	}
	int p0=0;
	int lst=n+1;
	for(int i=1;i<=n;++i){
		int rt=gmin(1,i);
		if(rt!=lst){
			a[i]=rt;
			lst=rt;
			if(rt==0){
				p0=i;
				break;
			}
		}
	}
	int nxt=n+1;
	for(int i=n;i>p0;--i){
		int rt=gmin(i,n);
		if(rt!=nxt){
			a[i]=rt;
			nxt=rt;
		}
	}
	for(int i=1;i<=n;++i){
		if(a[i]==-1){
			continue;
		}
		fg[a[i]]=1;
		int pl=i-1;
		while(pl>=1 && a[pl]==-1){
			lim[pl]=max(lim[pl],a[i]);
			--pl;
		}
		int pr=i+1;
		while(pr<=n && a[pr]==-1){
			lim[pr]=max(lim[pr],a[i]);
			++pr;
		}
	}
	ln=0;
	for(int i=1;i<=n;++i){
		if(a[i]==-1){
			++ln;
			seq[ln]=i;
		}
	}
	sort(seq+1,seq+ln+1,cmp);
	int px=0;
	for(int i=0;i<n;++i){
		if(fg[i]==0){
			++px;
			a[seq[px]]=i;
		}
	}
	vector<int> ans={};
	for(int i=1;i<=n;++i){
		ans.push_back(a[i]);
	}
    return ans;
}
//answer 100pts
