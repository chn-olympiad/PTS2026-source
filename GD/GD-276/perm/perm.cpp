/*
0 1
6
4 2 3 5 0 1

*/
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+7;
int n,m,T,mn[N],mn_[N],a[N],cnt;
bool vis[N];
struct node{
	int l,r,c;
}p[N];
bool cmp(node x,node y){
	return x.c>y.c;
}
void init(int c,int t){
	return;
}
std::vector<int> perm(int n) {
	cnt++;
	for(int i=1;i<=n;i++) vis[i-1]=0;
	int la=1,m=0;
	mn[n]=0;
    for(int i=1;i<=n;i++){
    	if(i!=1) mn_[i]=query(0,i-2);
		if(i!=n){
			mn[i]=query(i,n-1);
		}
		if(mn[i]!=mn[i-1]||i==1){
	    	if(la+1<i) p[++m]=(node){la+1,i-1,mn[la]};
	    	a[i]=mn[i],vis[a[i]]=1,la=i;
		}
	}
	la=n,mn_[1]=0;
	for(int i=n;i>=1;i--){
		if(mn_[i]!=mn_[i+1]||i==n){
			if(i+1<la) p[++m]=(node){i+1,la-1,mn_[la]};
			a[i]=mn_[i],vis[a[i]]=1,la=i;
		}
	}
	sort(p+1,p+m+1,cmp);
	int pos=n-1;
	for(int i=1;i<=m;i++){
		for(int j=p[i].l;j<=p[i].r;j++){
			while(vis[pos]) pos--;
			a[j]=pos,vis[pos]=1;
		}
	}
	std::vector<int> ans;
	for(int i=1;i<=n;i++) ans.push_back(a[i]),mn[i]=mn_[i]=0;
    return ans;
}
