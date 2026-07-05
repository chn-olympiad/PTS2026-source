#include<iostream>
#include<vector>
#include<algorithm>
#include<set>
#include "perm.h"

const int N=3e4+7;
int x,mx,nx,mid,mn;

void init(int c,int t){
	return;
}

std::vector<int> perm(int n){
	std::vector<int> res(n);
	std::set<int> s;
//	std::cout<<query(0,5)<<"f\n";
//	top=0;
	for(int i=0;i<n;++i)
		s.insert(i);
	int l=0,r=n-1;
	while(l<=r){
		mid=(l+r)>>1;
		if(query(0,mid)>0)
			r=mid-1;
		else l=mid+1;
	}
	r=l;
	mx=res[l]=0,x=1;
	s.erase(l);
//	std::cout<<"f"<<l<<"\n";
	while(l>0||r<n-1){
//		std::cout<<l<<" "<<n-1<<"\n"; 
		if(query(l,n-1)>mx+1){
			int nrl=r+1,nrr=n-1;
			while(nrl<=nrr){
				mid=(nrl+nrr)>>1;
//				if(l>mid)
//				std::cout<<" "<<l<<" "<<mid<<"\n";
//				if(l>mid)
//					std::cout<<"f";
				nx=query(l,mid);
				if(nx>mx+1)
					nrr=mid-1;
				else nrl=mid+1;
//				std::cout<<"f";
			}			
			r=nrl;
			int p=query(l,r);
			if(r!=l+1&&p-1>=mx+2){
//				a[++top]={l+1,r-1,mx+2,x-1};
//				int i=top;
				std::set<int>::iterator it=s.begin();
				while(*it<l+1)
					++it;
				std::set<int>::iterator oid=it;
				for(int i=mx+2;i<=p-1;++i){
					res[*it]=i;
					++it;
				}
				s.erase(oid,it);
			}
			res[r]=mx+1;
			s.erase(r);
			mx=p-1;
		}else{
			int nll=0,nlr=l-1;
			while(nll<=nlr){
				mid=(nll+nlr)>>1;
//				if(mid>r)
//					std::cout<<"f";
//				std::cout<<" "<<mid<<" "<<r<<"\n";
				nx=query(mid,r);
				if(nx>mx+1)
					nll=mid+1;
				else nlr=mid-1;
			}
			l=nlr;
			int p=query(l,r);
			if(l!=r-1&&p-1>=mx+2){
//				a[++top]={l+1,r-1,mx+2,x-1};
//				int i=top;
				std::set<int>::iterator it=s.begin();
				while(*it<l+1)
					++it;
				std::set<int>::iterator oid=it;
				for(int i=mx+2;i<=p-1;++i){
					res[*it]=i;
					++it;
				}
				s.erase(oid,it);
			}
			res[l]=mx+1;
			s.erase(l);
//			std::cout<<l<<" "<<r<<"\n";
			mx=p-1;
		}
//		std::cout<<"f "<<l<<" "<<r<<"\n";
	}
//	std::cout<<"\n";
//	for(int i=0;i<n;++i)
//		std::cout<<res[i]<<" ";
//	std::cout<<"\n";
	return res;
}

//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static