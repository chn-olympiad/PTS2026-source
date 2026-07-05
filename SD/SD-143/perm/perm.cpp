#include<bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
#define pll pair<ll,ll>
#define fst first
#define snd second
typedef long long ll;
using namespace std;
int const N=3e4+10;
int _id=0;
void init(int c,int t){
	_id=c;
}
int a[N],b[N],pos[N],tmp[N];
stack<int> wt;
vector<int> ans;
vector<int> perm(int n){
	for(int i=0;i<=n;i++) a[i]=b[i]=-1,pos[i]=tmp[i]=-1;
	vector<int>().swap(ans);
	while(wt.size()) wt.pop();
	ans.resize(n);
	int pos0=n-1;
	b[0]=a[n-1]=n;
	for(int i=n-2;i>=0;i--){
		a[i]=query(0,i);
		// printf("a: i=%d %d\n",i,a[i]);
		if(a[i]==0) break;
		pos0--;
	}
	pos[0]=pos0;
	// printf("pos0=%d\n",pos0);
	for(int i=pos0;i>=0;i--){
		if(b[i]==-1) b[i]=query(i,n-1);
		if(i!=pos0&&b[i]!=b[i+1]) pos[b[i+1]]=i;
		// printf("b: i=%d %d\n",i,b[i]);
	}
	for(int i=pos0;i<=n-1;i++){
		if(i!=pos0&&a[i]!=a[i-1]) pos[a[i-1]]=i;
	}
	int l=pos0,r=pos0;
	for(int i=1,j=1;i<n;i++){
		if(pos[i]!=-1){
			if(pos[i]<l){
				for(int k=l-1;k>pos[i];k--) wt.push(k);
				l=pos[i];
			}
			else{
				for(int k=r+1;k<pos[i];k++) wt.push(k);
				r=pos[i];
			}
			int nxt=min(b[l],a[r]);
			// printf("i=%d l=%d r=%d\n",i,l,r);
			for(int k=j+1;k<nxt;k++){
				if(wt.size()==0){
					// printf("i=%d j=%d k=%d l=%d r=%d\n",i,j,k,l,r);
					fflush(stdout);
					assert(0);
				}
				int p=wt.top(); wt.pop();
				tmp[k]=p;
			}
			j=nxt;
		}
	}
	for(int i=0;i<n;i++){
		if(pos[i]==-1) pos[i]=tmp[i];
		ans[pos[i]]=i;
	}
	// for(int i=0;i<n;i++) printf("%d ",ans[i]);
	// printf("\n");
	return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/