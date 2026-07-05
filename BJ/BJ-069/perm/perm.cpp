#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

const int N=3e4+5;
int pre[N],suf[N];
std::queue<int> q;
void init(int c, int t){
    return;
}
std::vector<int> perm(int n){
	while(!q.empty()) q.pop();
	memset(pre,0,sizeof(pre));
	memset(suf,0,sizeof(suf));
	int p0=0;
	for(int i=n-2;i>=0;i--){
		suf[i]=query(0,i);
		if(suf[i]==0){p0=i+1;break;}
	}
	for(int i=1;i<=p0;i++){
		pre[i]=query(i,n-1);
	}
	// for(int i=1;i<=p0;i++) printf("%d ",pre[i]);printf("\n");
	// for(int i=p0;i<=n-2;i++) printf("%d ",suf[i]);printf("\n");

	std::vector<int> ans(n,-1);
	ans[p0]=0;
	int ptr_pre=p0,ptr_suf=p0;
	for(int i=1;i<n;i++){
		int f=0;

		while(ptr_pre>=1 && pre[ptr_pre]==i){
			// printf("pre: %d %d\n",i,ptr_pre-1);
			q.push(ptr_pre-1);
			--ptr_pre;
		}
		if(pre[ptr_pre+1]==i) ans[ptr_pre]=i,f=1;

		while(ptr_suf<=n-2 && suf[ptr_suf]==i){
			// printf("suf: %d %d\n",i,ptr_suf+1);
			q.push(ptr_suf+1);
			++ptr_suf;
		}
		if(suf[ptr_suf-1]==i) ans[ptr_suf]=i,f=1;

		// printf("%d %d\n",i,f);
		if(!f){
			while(true){
				// assert(!q.empty());
				int x=q.front();q.pop();
				if(ans[x]==-1){
					ans[x]=i;
					break;
				}
			}
		}
	}
	return ans;
}
