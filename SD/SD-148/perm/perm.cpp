#include "perm.h"
#include<bits/stdc++.h>
using pii = std::pair<int,int>;
using tii = std::pair<pii,int>;
int cases;
void init(int c, int t) {
	cases=c;
    return;
}
int a1[15][15],b[500050],rd[500050],rk[500050],bt[500050];
std::vector<tii>sav;
int ans[500050];
int bns(int x,int op,int n,int l,int r){
	if(op==1){// rd [s,n] 递减 要找下标最大的 >x 的位置(t) 此时 x 在 [t+1,n] 之间 
		int anss=1; 
//		std::cout<<l<<" "<<r<<std::endl;
		while(l<=r){
			int mid=(l+r)>>1;
			if(rd[mid]<x)r=mid-1;
			else l=mid+1,anss=mid; 
		} 
		return b[rd[anss]]+1;
	}else{// rk [1,s] 递增 要找下标最小的 >x 的位置(t) 此时 x 在 [1,t-1] 之间 
		int l=1,r=n,anss=1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(rk[mid]<x)l=mid+1;
			else r=mid-1,anss=mid;
		}
		return anss-1;
	}
}
std::set<int>st;
int sc(int l,int r){
	int x=*st.lower_bound(l);
	st.erase(x);
	return x;
}
std::vector<int> perm(int n) {
	for(int i=0;i<=n;i++)ans[i]=-1,b[i]=bt[i]=0;
	/*
    if(n<=10){
    	std::vector<pii>s[15];
    	for(int i=0;i<=n;i++)ans[i]=-1,b[i]=0;
    	for(int l=1;l<=n;l++)
    		for(int r=l+1;r<=n;r++)
    			a1[l][r]=query(l-1,r-1);	
		for(int l=1;l<=n;l++){
			for(int r=l+1;r<=n;r++){
				if(l>1)s[a1[l][r]].push_back({1,l-1});
				if(r<n)s[a1[l][r]].push_back({r+1,n});
			}
		}
	//	for(int i=0;i<=n;i++)std::sort(s[i].begin(),s[i].end(),[](pii x,pii y){return x.second-x.first<y.second-y.first});
		for(int l=1;l<=n;l++)
			for(int r=l+1;r<n;r++)
				if(a1[l][r+1]!=a1[l][r])
					ans[r+1]=a1[l][r],b[a1[l][r]]=1;
		for(int l=2;l<=n;l++)
			for(int r=l+1;r<=n;r++)
				if(a1[l-1][r]!=a1[l][r])
					ans[l-1]=a1[l][r],b[a1[l][r]]=1;
		int cnt=1;
		for(int i=0;i<n;i++){// ???有问题??? 
			if(b[i]==0){
				while(ans[cnt]!=-1)++cnt;
				ans[cnt]=i;
			}
		} 
		std::vector<int> g;
		for(int i=1;i<=n;i++)g.push_back(ans[i]);
		return g;
	}*/
	if(cases>=9&&cases<=10){// p[0]=0 
		for(int r=2;r<=n;r++)
			rd[r]=query(0,r-1);
		
		ans[1]=0,b[0]=1;
		for(int r=2;r<n;r++)
			if(rd[r+1]!=rd[r])
				ans[r+1]=rd[r],b[rd[r]]=1;
		int cnt=1;
		for(int i=0;i<n;i++){//对的 
			if(b[i]==0){
				while(ans[cnt]!=-1)++cnt;
				ans[cnt]=i;
			}
		}
		std::vector<int> g;
		for(int i=1;i<=n;i++)g.push_back(ans[i]);
		return g;
	} 
	if(cases>=11&&cases<=12){
		int sq=-1,i=1;
		for(i=1;sq!=0&&i<=n;i++){
			sq=query(i+1-1,n-1);
			ans[i]=sq,b[sq]=1;
		}
		int cnt=1;
		for(int i=0;i<n;i++){//对的 
			if(b[i]==0){
				while(ans[cnt]!=-1)++cnt;
				ans[cnt]=i;
			}
		}
		std::vector<int> g;
		for(int i=1;i<=n;i++)g.push_back(ans[i]);
		return g;
	}
	int rx=-1,l,r;
	for(int i=0;i<=n;i++)rd[i]=-1;
	for(l=2;l<=n;l++){
		rd[l]=query(l-1,n-1);
		if(rd[l]!=rd[l-1])ans[l-1]=rd[l],bt[rd[l]]=l-1;
		if(rd[l]!=rd[l-1]&&l>=2)b[rd[l-1]]=l-1;
		if(rd[l]==0)break;
	}
	b[rd[l]]=l;
	for(int i=0;i<=n;i++)rk[i]=-1;
	rk[n]=n;ans[n+1]=n,bt[n]=n+1;
	for(r=n-1;r>=1;r--){
		if(ans[r+1]==0)rk[r]=0;
		else rk[r]=query(1-1,r-1);
		if(rk[r]!=rk[r+1])ans[r+1]=rk[r],bt[rk[r]]=r+1;
		if(rk[r]==0)break;
	}
//	for(int i=1;i<=n;i++)std::cout<<rd[i]<<" ";
//	std::cout<<std::endl;
	int cnt=1;
	sav.clear();st.clear();
	for(int i=0;i<n;i++){
		if(bt[i]==0){
			int lx=bns(i,1,n,1,l),rx=bns(i,2,n,r,n);
			sav.push_back({{lx,rx},i});
		}//else s.push_back({{b[i],b[i]},i});
	}
	for(int i=1;i<=n;i++)if(ans[i]==-1)st.insert(i);
	std::sort(sav.begin(),sav.end(),[](tii x,tii y){
		if(x.first.second!=y.first.second)return x.first.second<y.first.second;
		if(x.first.first!=y.first.first)return x.first.first<y.first.first;
		return x.second<y.second;
	});
//	for(auto x:sav){
//		std::cout<<x.first.first<<" "<<x.first.second<<" "<<x.second<<std::endl;
//	}
	for(auto _:sav){
		auto lr=_.first;
		int x=_.second;
		ans[sc(lr.first,n)]=x;
	}
	std::vector<int> g;
	for(int i=1;i<=n;i++)g.push_back(ans[i]);
	return g;
// 这个 grader 写的怎么是 n^3 的？？ 
}
//12:23 
