#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=8e4+20;
struct cy{
	int s,w,id,t;
}z[N];
bool vis[N];
int a[N],n;
bool cmp(cy x,cy y){
	return x.w<y.w;
}
priority_queue<int,vector<int>,greater<int> > p;
void init(int c,int t){
	return ;
}
vector<int> perm(int n) {
	//freopen("perm2.in","r",stdin);
	//freopen("perm2.out","w",stdout);
    vector<int> ans;
    int g=-1,lst=0,tot=0;
    for(int i=0;i<n;i++) a[i]=-1,vis[i]=0;
    for(int i=0;i<n;i++){
    	int x=query(0,i);
    	if(x!=lst){
    		vis[lst]=1;
    		a[i]=lst;
    		if(lst==0) g=i;
    		if(i!=g){
    			if(tot!=0) {
    				tot++;
    				z[tot].s=i-z[tot-1].id-1,z[tot].id=i,z[tot].w=lst;
				}
    			else tot++,z[tot].s=i-g-1,z[tot].id=i,z[tot].w=lst;
    			z[tot].t=1;
			}
    		lst=x;
		}
	}
	if(g==0){
		int t=0;
		for(int i=0;i<n;i++) {
			if(a[i]==-1){
				while(vis[t]) t++;
				a[i]=t++;
			}
			ans.push_back(a[i]);
		}
	}
	else{
		lst=0;
		int o=0;
		for(int i=g;i>=0;i--){
			int x=query(i,n-1);
			if(x!=lst&&i!=g){
				vis[lst]=1;
				a[i]=lst;
				++tot;
				z[tot].id=i,z[tot].w=lst;
				o++;
				if(o==1) z[tot].s=g-i-1;
				else z[tot].s=z[tot-1].id-i-1;
				z[tot].t=2;
			}
			lst=x;
		}
		sort(z+1,z+1+tot,cmp);
		for(int i=0;i<n;i++){
			if(!vis[i]) p.push(i);
		}
		int cnt=1,lx=-1,rx=-1;
		for(int i=1;i<=tot;i++){
			if(lx==-1&&z[i].id<g){
				for(int x=z[i].id+1;x<g;x++) {
					a[x]=p.top(),p.pop();
				}
				lx=i;
			}
			else if(z[i].id<g){
				for(int x=z[i].id+1;x<z[lx].id;x++){
					a[x]=p.top(),p.pop();
				}
				lx=i;
			}
			if(rx==-1&&z[i].id>g){
				for(int x=z[i].id-1;x>g;x--) {
					a[x]=p.top();
					p.pop();
				}
				rx=i;
			}
			else if(z[i].id>g){
				for(int x=z[i].id-1;x>z[rx].id;x--){
					a[x]=p.top(),p.pop();
				}
				rx=i;
			}
		}
		for(int i=0;i<n;i++){
			ans.push_back(a[i]);
		}
	}
	return ans;
}
