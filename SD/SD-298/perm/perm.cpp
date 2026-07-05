#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
int hol,idx,a[N];
bool vis[N];
vector<int> ans;
void init(int c,int t){
	hol=c;return;
}
vector<int> perm(int n){
	for(int i=0;i<=n;i++)a[i]=0;
	ans.clear();
	if(hol>=9&&hol<=10){
		int cur=1;idx=1;
		for(int i=1;i<n;i++){
			int x=query(0,i);
			if(x!=cur)a[i]=cur,vis[cur]=1,cur=x;
		}ans.push_back(0);
		for(int i=1;i<n;i++){
			if(a[i])ans.push_back(a[i]);
			else{
				while(idx<n&&vis[idx])idx++;
				ans.push_back(idx);
				vis[idx]=1;
			}
		}
		return ans;
	}else if(hol>=11&&hol<=12){
		int pos=0;
		for(int i=0;i<n;i++){
			int x=query(i,i);
			if(x){
				pos=i;break;
			}
		}int l=pos,r=pos,cur=2;
		for(int i=1;i<n;i++,cur++){
			int lans=0,rans=0;
			if(l>=1)lans=query(l-1,r);
			if(r<n-1)rans=query(l,r+1);
			if(lans==cur)a[--l]=cur-1;
			else a[++r]=cur-1;
		}for(int i=0;i<n;i++){
			ans.push_back(a[i]);
		}
		return ans;
	}else{
		for(int i=0;i<n;i++)ans.push_back(i);
		return ans;
	}
}
