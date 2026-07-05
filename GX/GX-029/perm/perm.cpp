#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int a[30001],b[30001];
bool vis[30001];
pair<int,int> half(int x,int y,int m,int n){
	int l,r,mid,ans,cnt,rer;
	l=y,r=n-1,mid=-1,ans=-1,cnt=-1;
	while(l<=r){
	    mid=(l+r)/2;
	    cnt=query(x,mid);
	    if(cnt>m){
		    r=mid-1;
		    ans=mid;
		    rer=cnt;
		}
		else {
			l=mid+1;
		}
	}
	if(ans!=-1)return {ans,rer};
	l=0,r=x,mid=-1,ans=-1,cnt=-1;
	while(l<=r){
		mid=(l+r)/2;
	    cnt=query(mid,y);
		if(cnt>m){
			l=mid+1;
			ans=mid;
			rer=cnt;
		}
		else {
			r=mid-1;
		}
	}
	if(ans!=-1)return {ans,rer};
	return {0,0};
}
vector<int> perm(int n) {
	auto er=half(0,0,0,n);
	int opt=er.first,cull=er.second;
	cull=1;
	vis[0]=true;
	int l=opt,r=opt;
	while(l!=0||r!=n-1){
		auto w=half(l,r,cull,n);
		a[w.first]=cull;
		if(w.first<l){
			b[w.first]+=w.second;;
			b[l]-=w.second;;
			l=w.first;
		}
		if(r<w.first){
			b[r+1]+=w.second;;
			b[w.first+1]-=w.second;;
			r=w.first;
		}
		vis[cull]=true;
		cull=w.second;
	}
	for(int i=1;i<n;i++){
		b[i]+=b[i-1];
	}
	for(int i=opt-1,j=opt+1,u=0;i>=0||j<=n-1;){
		if(b[i]<b[j]&&i>=0){
			if(a[i]==0){
			    while(vis[u]==true&&u<b[i])u++;
			    if(u<b[i]&&vis[u]==false){
			    	a[i]=u;
		    		vis[u]=true;
		    	}
			}
			i--;
		}
		else if(j<=n-1){
			if(a[j]==0){
				while(vis[u]==true&&u<b[j])u++;
			    if(u<b[j]&&vis[u]==false){
		    		a[j]=u;
	    			vis[u]=true;
	    		}
			}
			j++;
		}
		else if(i>=0){
			if(a[i]==0){
			    while(vis[u]==true&&u<b[i])u++;
			    if(u<b[i]&&vis[u]==false){
			    	a[i]=u;
		    		vis[u]=true;
		    	}
			}
			i--;
		}
	}
	for(int i=opt-1,j=opt+1,u=0;i>=0||j<=n-1;){
		if(opt-i<j-opt&&i>=0){
			if(a[i]==0){
			    while(vis[u]==true)u++;
			    a[i]=u;
		    	vis[u]=true;
			}
			i--;
		}
		else if(j<=n-1){
			if(a[j]==0){
				while(vis[u]==true)u++;
		    	a[j]=u;
	    		vis[u]=true;
			}
			j++;
		}
		else if(i>=0){
			if(a[i]==0){
			    while(vis[u]==true)u++;
			    a[i]=u;
		    	vis[u]=true;
			}
			i--;
		}
	}
	vector<int> cj;
	for(int i=0;i<n;i++){
		cj.push_back(a[i]);
		a[i]=b[i]=vis[i]=0;
	}
    return cj;
}
