#include<bits/stdc++.h>
#include "perm.h"
int tmp[30010],vis[30010];
int c1;
std::pair<int,int> xz[30010];
void init(int c, int t) {
	c1=c;
    return;
}
bool cmp(std::pair<int,int> a,std::pair<int,int> b){
	if(a.first==b.first) return a.second>b.second;
	return a.first<b.first;
}
std::vector<int> perm(int n) {
	for(int i=0;i<=n;i++) vis[i]=tmp[i]=xz[i].first=xz[i].second=0;
    int l=0,r=n-1,mid,ans=0;
	if(query(0,0)==1) ans=0;
	else{
		while(l<=r){
    		mid=(l+r)>>1;
    		if(query(l,mid)>0) r=mid-1,ans=mid;
    		else l=mid+1;
		}
	}
	std::vector<int> p;
	std::priority_queue<int> q,q1;
    if(ans==0){
    	int lst=1,nw=0,lstp=0,l;
    	for(int i=1;i<n;i++){
    		q.push(i);
    		nw=query(0,i);
    		if(nw==lst) continue;
//    		std::cout<<nw<<" "<<lst<<" "<<lstp<<"\n";
    		for(int j=lst;j<nw;j++){
//    			std::cout<<j<<"***";
    			int pp=q.top();q.pop();
    			tmp[pp]=j;
			}
    		lst=nw,lstp=i;
		}
		for(int i=0;i<n;i++) p.push_back(tmp[i]);
		return p;
	}
//	std::cout<<ans<<" ";
	int flg=0,lst=1,lstp=ans,nw=0;
	l=ans,r=ans;
	if(c1==11||c1==12){
		int l=0,r=ans;
		for(int i=n-2;i>=ans;i--){
			tmp[i+1]=query(l,i);
		}
		l=ans,r=n-1;
		for(int i=1;i<=ans;i++) tmp[i-1]=query(i,n-1);
		for(int i=0;i<n;i++) p.push_back(tmp[i]);
		return p;
	}
	while(1){
		if(l==0&&r==n-1) break;
		if(l==0) flg=1;
		if(r==n-1) flg=0;
//		std::cout<<l<<" "<<r<<" "<<flg<<" "<<nw<<" "<<lst<<"***\n";
		if(flg==0){
			nw=query(0,r);
			if(nw>lst){
				l--,nw=query(l,r),q.push(-l);
				while(nw==lst&&l>0){l--,nw=query(l,r),q.push(-l);}
				int i=lst;
//				for(int i=lst;i<nw;i++){
					while(!q.empty()&&i<nw){int t=-q.top();q.pop();tmp[t]=i;i++;}
					while(!q1.empty()&&i<nw){int t=q1.top();q1.pop();tmp[t]=i;i++;}
//				}
				lst=nw;
			}
			else flg=1;
		}
		else{
			nw=query(l,n-1);
			if(nw>lst){
				r++,nw=query(l,r),q1.push(r);
				while(nw==lst&&r<n-1){r++,nw=query(l,r),q1.push(r);}
				int i=lst;
//				for(int i=lst;i<nw;i++){
					while(!q1.empty()&&i<nw){int t=q1.top();q1.pop();tmp[t]=i;i++;}
					while(!q.empty()&&i<nw){int t=-q.top();q.pop();tmp[t]=i;i++;}
//				}
				lst=nw;
			}
			else flg=0;
		}
	}
	p.clear();
	for(int i=0;i<n;i++) p.push_back(tmp[i]);
//	for(int i=0;i<n;i++) std::cout<<tmp[i]<<" ";
//	for(int i=0;i<n;i++) p.push_back(0);
	return p;
}
