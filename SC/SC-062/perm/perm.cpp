#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int Case;
void init(int c,int t){
	Case=c;
	return;
}
struct Node{
	int pre,nxt;
}lk[30010];
void del(int u){
	int pr=lk[u].pre,nx=lk[u].nxt;
	if(pr>=0) lk[pr].nxt=nx;
	if(nx>=0) lk[nx].pre=pr;
}
vector<int> ans;
vector<int> perm(int n){
	ans.clear();
	ans.resize(n,-1);
	for(int i=0;i<n;i++){
		lk[i].nxt=(i+1<n)?i+1:-1;
		lk[i].pre=i-1;
	}
	if(Case==9||Case==10){
		int cur=1;
		ans[0]=0;
		del(0);
		for(int i=1;i<n;i++){
			int val;
			if((val=query(0,i))>cur){
				for(int j=cur,pos=i;j<val;j++){
					ans[pos]=j;
					del(pos);
					pos=lk[pos].pre;
				}
				cur=val;
			}
		}
		return ans;
	}
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(query(l,mid)) r=mid;
		else l=mid+1;
	}
	ans[l]=0;
	del(l);
	int L=l,R=l;
	int cur=1;
	while(1){
		int flag=(query(0,R)>=cur+1);
		if(flag){
			int pos=L-1,val;
			while((val=query(pos,R))<=cur) pos--;
			for(int i=cur,j=pos;i<val;i++,j=lk[j].nxt){
				ans[j]=i,del(j);
			}
			L=pos,cur=val;
		}
		else{
			int pos=R+1,val;
			while((val=query(L,pos))<=cur) pos++;
			for(int i=cur,j=pos;i<val;i++,j=lk[j].pre){
				ans[j]=i,del(j);
			}
			R=pos,cur=val;
		}
		if(L==0&&R==n-1) break;
	}
	return ans;
}