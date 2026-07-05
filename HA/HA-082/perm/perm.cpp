#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

int Tid;

struct node{
	int opt,k;
};

void init(int c, int t) {
	Tid=c;
    return;
}

vector<int> perm(int n) {
	vector<node> res(n+5);
	vector<int> ans(n);
	int tong[n+5];
	int h[n+5];
	memset(tong,0,sizeof tong);
	
	if (Tid==9||Tid==10){
		int k=-1,lk=-1,idx=0,flag=0;
		for (int i=n-2;i>=0;i--){
			k=query(0,i);
			if (k!=lk){
				lk=k;
				ans[i+1]=k;
				tong[k]=1;
			}
		}
		tong[0]=1;
		int cnt=-1;
		for (int i=0;i<=n-1;i++){
			if (!tong[i]) h[++cnt]=i;
		}
		cnt=-1;
		for (int i=1;i<=n-1;i++) {
			if (ans[i]==0) ans[i]=h[++cnt];
		}
//		for (int i=0;i<=n-1;i++) printf("%lld ",ans[i]);
//		puts("");
		return ans;
	}
	
	if (Tid==11||Tid==12){
		int k=-1,lk=-1,idx=0;
		for (int i=1;i<n;i++){
			k=query(i,n-1);
			if (i==n-1) idx=n-2;
			if (k!=lk){
				lk=k;
				ans[i-1]=k;
			}
			else {
				idx=i-2;
				break;
			}
		}
		for(int i=n-2;i>idx;i--){
			k=query(0,i);
			ans[i+1]=k;
		}
		for (int i=0;i<=n-1;i++){
			if (i==idx+1) continue;
			tong[ans[i]]=1;
		}
		for (int i=0;i<=n-1;i++) {
			if (!tong[i]){
				ans[idx+1]=i;
				break;
			}
		}
//		printf("%d\n",idx);
//		for (int i=0;i<n;i++) printf("%d ",ans[i]);
//		puts("");
		return ans;
	}
	
	if (Tid>=1&&Tid<=3) {
		
	}

	int k=-1,lk=-1;
	for (int i=0;i<n;i++) res[i].opt=0,res[i].k=0;
	for (int i=1;i<=n-1;++i) {
		k=query(i,n-1);
		if (k!=lk){
			lk=k;
			res[i-1]=(node){0,k};
		}
		else res[i-1]=(node){1,k};
	}
	k=-1,lk=-1;
	for (int i=n-2;i>=0;--i) {
		k=query(0,i);
		if (k!=lk){
			lk=k;
			res[i+1]=(node){0,k};
		}
		else if (res[i+1].opt==1) res[i+1]=(node){1,max(k,res[i+1].k)};
	}
	int cnt=-1;
	for (int i=0;i<n;i++){
		if (res[i].opt==0) tong[res[i].k]=1;
	}
	for (int i=0;i<n;i++){
		if (!tong[i]) h[++cnt]=i;
	}
	cnt=-1;
	for (int i=0;i<n;i++){
		if (res[i].opt==0) ans[i]=res[i].k;
		else ans[i]=h[++cnt];
//		printf("%lld %lld\n",res[i].opt,res[i].k);
//		printf("%lld ",ans[i]);
	}
//	puts("");
    return ans;
}
