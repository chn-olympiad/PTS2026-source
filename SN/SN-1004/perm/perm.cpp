#include "perm.h"
#include<iostream>
#include<vector>
using namespace std;
constexpr int N=3e4+5;
vector<int> v;
std::vector<int> perm(int n){
	v.clear(),v.resize(n,n);
	int L,R,pos;
	for(int i=0;i<n;i++)
		if(query(i,i)==1){ L=R=i,pos=0,v[i]=0; break; }//找到 0 的位置 
	while(L!=0||R!=n-1){//触碰不到边界
		pos++; 
		if(query(L,R)!=pos){
			for(int i=L;i<=R;i++)
				if(v[i]==n){ v[i]=pos; break; }
			continue;
		}
		if(query(0,R)>pos){//在左边 
			if(query(1,R)==pos){//左边界 
				v[0]=pos,L=0; continue;
			}
			int l=0,r=L,mid;//二分 
			while(l+1<r){
				mid=(l+r)>>1;
				if(query(mid,R)>pos)l=mid;
				else r=mid;
			}v[l]=pos,L=l;//找到，扩展边界 
		}else {//在右边 
			if(query(L,n-2)==pos){//右边界 
				v[n-1]=pos,R=n-1; continue;
			}
			int l=R,r=n-1,mid;
			while(l+1<r){
				mid=(l+r)>>1;
				if(query(L,mid)>pos)r=mid;
				else l=mid;
			}v[r]=pos,R=r;//扩展 
		}
	}
	for(int i=0;i<n;i++)
		if(v[i]==n)v[i]=++pos; 
	return v;
}void init(int c,int t){
	return;
}
