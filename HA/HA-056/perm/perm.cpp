#include<bits/stdc++.h>
#include"perm.h"
void init(int c,int t){
	return;
}
std::vector<int> perm(int n){
	std::vector<int>x(n);
	std::vector<std::pair<int,int>>g;
	bool t[30010];
	for(int i=0;i<=n;i++) t[i]=0;
	for(int i=0;i<n;i++) x[i]=-1;
	int l=0,r=n-1,mid=(l+r)>>1;
	while(l<r){
		mid=(l+r)>>1;
		int p=query(0,mid);
		if(p==0){
			l=mid+1;
		}
		else{
			r=mid;
		}
	}
	x[l]=0;
	t[0]=1;
	if(l==0){
		int last=1,p=query(0,n-2);
		x[n-1]=p;t[p]=1;
		for(int i=1;i<n-1;i++){
			int q=query(0,i);
			if(last<q) x[i]=last,t[last]=1;
			last=q;
		}
		int k=0;
		for(int i=0;i<n;i++){
			while(t[k]==1) k++;
			if(x[i]==-1) x[i]=k,t[k]=1;
			//std::cout<<x[i]<<' ';
		}
		return x;
	}
	else if(l==n-1){
		int last=1,p=query(1,n-1);
		x[0]=p;t[p]=1;
		for(int i=n-2;i>0;i--){
			int q=query(i,n-1);
			if(last<q) x[i]=last,t[last]=1;
			last=q;
		}
		int k=0;
		for(int i=n-1;i>0;i--){
			while(t[k]==1) k++;
			if(x[i]==-1) x[i]=k,t[k]=1;
			//std::cout<<x[i]<<' ';
		}
		return x;
	}
	else{
		x[0]=query(1,n-1);
		t[x[0]]=1;
		x[n-1]=query(0,n-2);
		t[x[n-1]]=1;
		g.push_back(std::make_pair(x[0],0));
		g.push_back(std::make_pair(x[n-1],n-1));
		int last=query(l,n-1);
		for(int i=l-1;i>0;i--){
			int q=query(i,n-1);
			if(last<q) x[i]=last,t[last]=1,g.push_back(std::make_pair(x[i],i));
			last=q;
		}
		last=query(0,l);
		for(int i=l+1;i<n-1;i++){
			int q=query(0,i);
			if(last<q) x[i]=last,t[last]=1,g.push_back(std::make_pair(x[i],i));
			last=q;
		}
		std::sort(g.begin(),g.end());
		int lp=l,rp=l,k=0;
		for(int i=0;i<g.size();i++){
			//std::cout<<std::endl<<g[i].first<<' '<<g[i].second<<std::endl;
			while(g[i].second<lp){
			    while(t[k]==1) k++;				
				if(x[lp]==-1) x[lp]=k,t[k]=1;
				lp--;
			}
			while(g[i].second>rp){
				while(t[k]==1) k++;	
				if(x[rp]==-1) x[rp]=k,t[k]=1;
				rp++;
			}
		}
		//for(int i=0;i<n;i++) std::cout<<x[i]<<' ';
		return x;
	}
	//std::cout<<l;
}