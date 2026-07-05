#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int cc,tt,a[30010],vis[30010];
vector<int> ans;
queue <int> tmp;
struct node{
	int v,x;
};
vector<node> d;
bool cmp(const node x,const node y){
	return x.v<y.v;
}
void init(int c, int t) {
	cc=c,tt=t;
    return;
}
vector<int> perm(int n) {
    for(int i=0;i<n;i++) a[i]=-1,vis[i]=0;
    ans.clear();d.clear();
	while(!tmp.empty()) tmp.pop();
    int l=0,r=n-2,fv=1e9,tag=1,mn=1e9;
    while(l<=r){
    	int v=query(l,r);
    	if(v!=fv){
    		if(tag){
    			a[r+1]=v;
    			d.push_back((node){v,r+1});
    			vis[v]=1;
    			if(v<mn){
    				if(r-l<n-2)l++;
    				r++;
    				fv=mn;
    				mn=v;
    				tag=0;
				}else fv=v;
			}else{
				a[l-1]=v;
				d.push_back((node){v,l-1});
				vis[v]=1;
				if(v<mn){
					r--;
					l--;
					fv=mn;
					mn=v;
					tag=1;
				}else fv=v;
			}
		}
		if(tag) r--;
		else l++;
	}
	sort(d.begin(),d.end(),cmp);
	l=d[0].x,r=d[1].x;
	if(l>r) swap(l,r);
	for(int i=l+1;i<r;i++) tmp.push(i);
	for(int i=2;i<d.size();i++){
		for(int j=d[i-1].v+1;j<d[i].v;j++){
			int u=tmp.front();tmp.pop();
			a[u]=j;vis[j]=1;
		} 
		int ds=d[i].x;
		if(ds<l){
			for(int j=ds+1;j<l;j++) tmp.push(j);
			l=ds;
		}else{
			for(int j=r+1;j<ds;j++) tmp.push(j);
			r=ds;
		}
	}
	for(int i=0,j=0;i<n;i++){
		//cout<<a[i]<<' ';
		while(vis[j]) j++;
		if(a[i]==-1) a[i]=j,j++;
		ans.push_back(a[i]);
	}
	//cout<<endl;
	return ans;
}

