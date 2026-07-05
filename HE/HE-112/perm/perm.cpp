#include "perm.h"
#include <bits/stdc++.h>
#include <vector>
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	int an[30010];
	memset(an,-1,sizeof(an));
	std::map<int,std::pair<int,int>> anl;
	std::map<std::pair<int,int>,int> ma; 
    std::vector <int> ans(n);
    ans[0]=query(1,n-1);
    ma[{1,n-1}]=ans[0]+1;
   // std::cout<<ans[0]<<"**&**\n";
    an[ans[0]]=0;
    ans[n-1]=query(0,n-2);	
    ma[{0,n-2}]=ans[n-1]+1;
    an[ans[n-1]]=n-1;
    if(an[0]==-1){
		int l=0,r=n-1;
		while(l<r){
			int mid=(l+r+1)/2;
			if(r-l==1){
				int zzz=query(l,l);
				if(zzz==1){
					ans[l]=0;
					an[0]=l;
				}else{
					ans[r]=0;
					an[0]=r;
				}
				break;
			}
			ma[{l,mid}]=query(l,mid)+1;
			if(ma[{l,mid}]-1){
				r=mid;	
			}else{
				l=mid+1;
			}
//			std::cout<<l<<'\n';
		}
		ans[l]=0;
    	an[0]=l;
	}
	int l=an[0],r=an[0];
	for(int i=1;i<n-1;i++){
//		std::cout<<l<<' '<<r<<' '<<an[i]<<' '<<i<<"\n";
		if(an[i]!=-1){
//			std::cout<<i<<"***\n";
			l=std::min(l,an[i]);
			r=std::max(r,an[i]);
			continue;
		}
		int d,e;
		if(ma[{0,r}]) d=ma[{0,r}]-1;
		else d=query(0,r),/*std::cout<<i<<d<<"*******",*/ma[{0,r}]=d+1;
		if(ma[{l,n-1}]) e=ma[{l,n-1}]-1;
		else e=query(l,n-1),ma[{l,n-1}]=e+1;
//		if(i==2) std::cout<<d<<e<<"*****(*^&&*^)"<<'\n';
		if(d>i&&e>i){
			anl[i]={l,r};
			continue;
		}
		if(d==i){
			int ll=r+1,rr=n-1;
			while(ll<rr){
				int mid=(ll+rr+1)/2;
				int f;
				if(ma[{l,mid}]) f=ma[{l,mid}]-1;
				else f=query(l,mid),ma[{l,mid}]=f+1;
				if(rr-ll==1&&ma[{l,mid}]-1!=i){
					rr=ll;
					break;
				}
				if(f!=i){
					rr=mid;
				}else{
					ll=mid+1; 
				}
			}
			ans[ll]=i;
			an[i]=ll;//std::cout<<'&'<<i<<ll<<' '<<rr<<"\n";
		}else{
			int ll=0,rr=l-1;
			while(ll<rr){
				int mid=(ll+rr+1)/2;
				int f;
				if(ma[{mid,r}]) f=ma[{mid,r}]-1;
				else f=query(mid,std::min(r,n-1)),ma[{mid,r}]=f+1;
				if(rr-ll==1&&ma[{mid,r}]-1!=i){
					ll=rr;
					break;
				}
				if(f!=i){
					ll=mid;
				}else{
					rr=mid-1; 
				}
			}
			ans[ll]=i;
			an[i]=ll;
			
		}
		l=std::min(l,an[i]);
		r=std::max(r,an[i]);
	}//for(int i=0;i<n;i++) std::cout<<ans[i]<<' ';std::cout<<"\n";
	for(int i=1;i<n;i++){
		if(an[i]!=-1) continue;
		for(int j=anl[i].first;j<=anl[i].second;j++){//std::cout<<j<<ans[j]<<"@@\n";
			if(!ans[j]&&an[0]!=j){
				
				ans[j]=i;
				an[i]=j;
				break;
			} 
		}
	}
	for(int i=0;i<n;i++){
		if(!ans[i]&&an[0]!=i){
			ans[i]=n-1;
			an[n-1]=i;
			break;
		}
	}
//	for(int i=0;i<n;i++) std::cout<<ans[i]<<' ';std::cout<<"\n";
//	for(int i=0;i<n;i++) std::cout<<an[i]<<' ';
//	for(int i=1;i<=n;i++){
//		ans[an[i]]=i;
//	}
//	for(int i=0;i<n;i++){
//		for(int j=0;j<n;j++){
//			if(ma[{i,j}]&&ma[{i,j}]-1!=query(i,j)){
//				std::cout<<i<<' '<<j<<ma[{i,j}]-1<<'\n';
//			}
//		}
//	}
	return ans;
}
//chutirenchishuizhuheibeiluchizhongduleba
//buhuixiejiaohuti
//ysnb 
