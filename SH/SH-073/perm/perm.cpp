#include "perm.h"
#include<bits/stdc++.h>
const int N=30004;
std::vector<int> ans;
int id[N],p[N],stk[N],top,C;
void init(int c, int t) {
	C=c;
    return;
}
void solveA(int n){
	top=0;
	int x=0;
	for(int i=0;i<n;++i){
		int num=query(0,i);
		if(x<num){
			p[i]=x;
			id[x]=i;
			x++;
			while(x<num){
				int j=stk[top];
				top--;
				p[j]=x;
				id[x]=j;
				x++;
			}
		}
		else{
			stk[++top]=i;
		}
	}
}
void solveC(int n){
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)/2;
		if(query(l,mid)>0){
			r=mid;
		}
		else{
			l=mid+1;
		}
	}
	id[0]=l;
	p[l]=0;
	int x=0;
	top=0;
	for(int i=1;i<n;++i){
		if(x>i){
			int j=stk[top];
			top--;
			id[i]=j;
			p[j]=i;
			continue;
		}
		int num=query(0,r);
		if(num>i){
			int a=0,b=l-1,j=0;
			while(a<=b){
				int mid=(a+b)/2;
				int ret=query(mid,r);
				if(ret>i){
					a=mid+1;
					j=mid;
					num=ret;
				}
				else{
					b=mid-1;
				}
			}
			id[i]=j;
			p[j]=i;
			for(int k=j+1;k<l;++k){
				stk[++top]=k;
			}
			l=j;
			x=num;
		}
		else{
			int a=r+1,b=n-1,j=n-1;
			while(a<=b){
				int mid=(a+b)/2;
				int ret=query(l,mid);
				if(ret>i){
					b=mid-1;
					j=mid;
					num=ret;
				}
				else{
					a=mid+1;
				}
			}
			id[i]=j;
			p[j]=i;
			for(int k=r+1;k<j;++k){
				stk[++top]=k;
			}
			r=j;
			x=num;
		}
	}
}
void solve(int n){
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)/2;
		if(query(l,mid)>0){
			r=mid;
		}
		else{
			l=mid+1;
		}
	}
	id[0]=l;
	p[l]=0;
	int x=0;
	top=0;
	int lstnum=-1;
	if(l>n/2){
		for(int i=1;i<n;++i){
			if(x>i){
				int j=stk[top];
				top--;
				id[i]=j;
				p[j]=i;
				continue;
			}
			int num=lstnum;
			if(num<0)num=query(0,r);
			lstnum=num;
			if(num>i){
				while(l>0){
					l--;
					num=query(l,r);
					if(num>i){
						p[l]=i;
						id[i]=l;
						x=num;
						break;
					}
					else{
						stk[++top]=l;
					}
				}
			}
			else{
				while(r<n-1){
					r++;
					num=query(l,r);
					if(num>i){
						p[r]=i;
						id[i]=r;
						x=num;
						break;
					}
					else{
						stk[++top]=r;
					}
				}
				lstnum=-1;
			}
		}
	}
	else{
		for(int i=1;i<n;++i){
			if(x>i){
				int j=stk[top];
				top--;
				id[i]=j;
				p[j]=i;
				continue;
			}
			int num=lstnum;
			if(num<0)num=query(l,n-1);
			lstnum=num;
			if(!(num>i)){
				while(l>0){
					l--;
					num=query(l,r);
					if(num>i){
						p[l]=i;
						id[i]=l;
						x=num;
						break;
					}
					else{
						stk[++top]=l;
					}
				}
				lstnum=-1;
			}
			else{
				while(r<n-1){
					r++;
					num=query(l,r);
					if(num>i){
						p[r]=i;
						id[i]=r;
						x=num;
						break;
					}
					else{
						stk[++top]=r;
					}
				}
			}
		}
	}
}
std::vector<int> perm(int n) {
	for(int i=0;i<n;++i)id[i]=p[i]=-1;
	if(1<=C&&C<=3)solveC(n);
	else if(9<=C&&C<=10)solveA(n);
	else if(13<=C&&C<=14)solveC(n);
	else solve(n);
	ans.clear();
	for(int i=0;i<n;++i)ans.push_back(p[i]);
    return ans;
}
