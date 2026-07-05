#include<iostream>
#include<cstdio>
#include<vector>
#include "perm.h"
using namespace std;
int C;
void init(int c,int t){
	C=c;
	return ;
}
int n;
int que(int l,int r){
	if(l>r||l>=n||r<0)return -1;
	return query(l,r)-1;
}
const int MAXN=1e6+5;
int ans[MAXN];
vector<int> perm(int N){
	n=N;
	int p=-1;
	for(int i=0;i<n;i++){
		ans[i]=-1;
	}
	int l,r;
	if(9<=C&&C<=10){
		l=r=p=0;
	}else{
		l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(l,mid)>0){
				r=mid;
			}else{
				l=mid+1;
			}
		}
		p=l;		
	}

	ans[p]=0;
	int v=0;
	if(11<=C&&C<=12){
		while(l!=0||r!=n-1){
			if(l!=0&&que(l-1,r)>v){
				v++;l--;ans[l]=v;
			}else{
				v++;r++;ans[r]=v;
			}
		}
		vector<int>ret;
		for(int i=0;i<n;i++){
			ret.push_back(ans[i]);
		}
		return ret;
	}
	vector<int>emp;
	bool opt=0;
	if(l!=0&&que(0,p)>0){
		opt=0;
	}else{
		opt=1;
	}
	while(l!=0||r!=n-1){
//		printf("%d %d\n",l,r);
		if(!opt){
			int t=que(0,r);
			while(l-1>=0){
				l--;
				int tmp=que(l,r);
				if(tmp>v){
					ans[l]=v+1;
					v++;
					while(v!=tmp){
						v++;
						ans[emp.back()]=v;
						emp.pop_back();
					}
				}else{
					emp.push_back(l);
				}
				if(tmp==t)break;
			}
			opt=1;
		}else{
			int t=que(l,n-1);
			while(r+1<n){
				r++;
				int tmp=que(l,r);
				if(tmp>v){
					ans[r]=v+1;
					v++;
					while(v!=tmp){
						v++;
						ans[emp.back()]=v;
						emp.pop_back();
					}
				}else{
					emp.push_back(r);
				}
				if(tmp==t)break;
			}
			opt=0; 
		}
	}
	vector<int>ret;
	for(int i=0;i<n;i++)ret.push_back(ans[i]);
	return ret;
}
