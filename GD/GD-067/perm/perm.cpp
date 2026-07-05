#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t){ }
const int N=3e4+10;
int pre[N],suf[N],plc[N];
std::vector<int> perm(int n) {
	for(int i=0;i<n;i++) pre[i]=suf[i],plc[i]=-1;
	pre[n-1]=suf[0]=n;
	bool flag=false;
	for(int i=1;i<n-1;i++){
		if(flag){
			pre[i]=query(0,i);
		}else{
			suf[i]=query(i,n-1);
			if(suf[i]==0){
				pre[i-1]=query(0,i-1);
				pre[i]=query(0,i);
				plc[0]=i-1;
				flag=true;
			}
		}
	}
	if(!flag){
		suf[n-1]=query(n-1,n-1);
		if(suf[n-1]==0){
			pre[n-2]=query(0,n-2);
			// puts("here");
			plc[0]=n-2;
		}else{
			plc[0]=n-1;
		}
	}
	for(int i=plc[0];i>0;i--) if(suf[i]!=suf[i-1]) {
		plc[suf[i]]=i-1;
	}
	for(int i=plc[0];i<n-1;i++) if(pre[i]!=pre[i+1]){
		plc[pre[i]]=i+1;
	}
	// for(int i=0;i<n;i++) printf("%d ",pre[i]); puts("");
	// for(int i=0;i<n;i++) printf("%d ",suf[i]); puts("");
	int l=plc[0],r=plc[0];
	vector<int> free;
	vector<int> ans(n);
	for(int i=1;i<n;i++){
		if(plc[i]!=-1){
			if(plc[i]<l){
				for(int j=plc[i]+1;j<l;j++) free.push_back(j);
				l=plc[i];
			}else{
				for(int j=r+1;j<plc[i];j++) free.push_back(j);
				r=plc[i];
			}
			// printf("fix %d: %d, [%d,%d]\n",i,plc[i],l,r);
			// for(int i:free) printf("%d ",i); puts("");
			ans[plc[i]]=i;
		}else{
			// if(free.empty()){
			// 	puts("dump");
			// 	// for(int i:grader::p) printf("%d ",i); puts("");
			// 	for(int i=0;i<n;i++) printf("%d ",pre[i]); puts("");
			// 	for(int i=0;i<n;i++) printf("%d ",suf[i]); puts("");
			// 	printf("err put %d\n",i);
			// }
			ans[free.back()]=i;
			// printf("free %d: %d\n",i,free.back());
			free.pop_back();
		}
	}
	// for(int i:ans) printf("%d ",i); puts("");
	return ans;
}
