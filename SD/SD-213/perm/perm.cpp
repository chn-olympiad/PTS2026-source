#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
const int N=3e4+5;
int f[N],g[N],x0,nn,p[N],t[N];
int get_qq(int l,int r){
	if(l==0&&r==nn-1) return nn;
	else return query(l,r);
}
vector<int> ans,emp;
vector<int> perm(int n){
	x0=0;nn=n;
	for(int i=n-1;i>=0;i--){
		f[i]=get_qq(0,i);
		if(f[i]==0){x0=i+1;break;}
	}
	for(int i=0;i<=x0;i++) g[i]=get_qq(i,n-1);
	for(int i=0;i<n;i++) p[i]=t[i]=-1;p[x0]=0;
	for(int i=x0+1;i<n;i++) if(f[i]!=f[i-1]) p[i]=f[i-1];
	for(int i=x0-1;i>=0;i--) if(g[i]!=g[i+1]) p[i]=g[i+1];
	for(int i=0;i<n;i++) if(p[i]!=-1) t[p[i]]=i;
	ans.clear();ans.resize(n);int l=x0,r=x0;ans[x0]=0;emp.clear();
	for(int i=1;i<n;i++){
		if(t[i]==-1){
			ans[emp.back()]=i;
			emp.pop_back();
		}
		else{
			ans[t[i]]=i;
			if(t[i]<l){
				l--;
				while(t[i]<l){
					emp.push_back(l);
					l--;
				}
			}
			if(r<t[i]){
				r++;
				while(r<t[i]){
					emp.push_back(r);
					r++;
				}
			}
		}
	}
	return ans;
}
