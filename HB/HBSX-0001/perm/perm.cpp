#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int pos0=-1;
	vector<int> ans,tag;
	vector<int> resl,resr;
	ans.resize(n),resl.resize(n),resr.resize(n),tag.resize(n);

	for(int i=0;i<n;++i) ans[i]=-1;
	resl[0]=resr[n-1]=n;
	for(int r=n-2;r>=0;--r){
		resr[r]=query(0,r);
		if(resr[r]==0) {pos0=r+1;break;}
	}
	if(pos0==-1) pos0=0;
	for(int l=1;l<=pos0;++l) resl[l]=query(l,n-1);

	for(int i=0;i<pos0;++i){
		if(resl[i]!=resl[i+1]) ans[i]=resl[i+1];
	}
	for(int i=pos0+1;i<n;++i){
		if(resr[i]!=resr[i-1]) ans[i]=resr[i-1];
	}
    ans[pos0]=0;

	vector<pair<int,int> > stk1,stk2;
	int cnt=0,top1=0,top2=0;
	for(int i=pos0-1;i>=0;--i){
		if(ans[i]==-1) ++cnt;
		else stk1.push_back(make_pair(ans[i],cnt)),cnt=0,++top1;
	}
	cnt=0;
	for(int i=pos0+1;i<n;++i){
		if(ans[i]==-1) ++cnt;
		else stk2.push_back(make_pair(ans[i],cnt)),cnt=0,++top2;
	}

	for(int i=0;i<n;++i){
		if(ans[i]!=-1) tag[ans[i]]=1;
	}

    reverse(stk1.begin(),stk1.end());
    reverse(stk2.begin(),stk2.end());

	int f1=pos0,f2=pos0;
	for(int i=0;i<n;++i){
		if(tag[i]) continue;
		int res1=1e9,res2=1e9;
		while(top1&&stk1[top1-1].second==0) --top1,--f1;
		while(top2&&stk2[top2-1].second==0) --top2,++f2;
		if(top1) res1=stk1[top1-1].first;
		if(top2) res2=stk2[top2-1].first;
		if(res1<res2){
			ans[--f1]=i;
			--stk1[top1-1].second;
		}
		else{
			ans[++f2]=i;
			--stk2[top2-1].second;
		}
	}
	return ans;
}