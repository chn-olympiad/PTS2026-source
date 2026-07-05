#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int a[30010];
vector<int> ans;
map<pair<int,int>,int> M;
int id,T;
void init(int c,int t){
	id=c,T=t;
}
int times;
int Query(int val,int l,int r){
	if(M.find({l,r})!=M.end()) return M[{l,r}];
	int x=query(l,r);
	times++;
	M[{l,r}]=x;
	return x;
}
queue<int> pos;
int POS[30010];
vector<int> perm(int n){
	for(int i=0;i<30000;i++) a[i]=-1,POS[i]=-1;
	M.clear();
	while(!pos.empty()) pos.pop();
	int l=0,r=n-1;
	if(id==9||id==10){
		r=0;
		a[0]=0;
		M[{0,0}]=1;
	}
	else{
		while(l<r){
			int mid=l+r>>1;
			if(Query(0,l,mid)) r=mid;
			else l=mid+1;
		}
		a[l]=0;
	}
	for(int i=1;i<n;i++){
		if(id==9||id==10){
			int j=r;
			while(j<n&&Query(i,0,j)==i) j++;
			if(j==r){
				for(int k=0;k<=r;k++){
					if(a[k]<0){
						a[k]=i;
						break;
					}
				}
			}
			else{
				a[j]=i;
				r=j;
			}
			continue;
		}
		if(id==13||id==14){
			if(r-l+1!=i||(l==0&&r==n-1)){
				int flag=0;
				if(l==0&&r==n-1) flag=-1;
				else flag=Query(i,l,r);
				if(flag!=i){
					a[pos.front()]=i;
					pos.pop();
					continue;
				}
			}
			int flag=0;
			if(r==n-1) flag=-1;
			else{
				if(l==0) flag=i;
				else flag=Query(i,0,r);
			}
			if(flag==i){
				int L=r+1,R=n-1;
				while(L<R){
					int mid=L+R>>1;
					if(Query(i,l,mid)==i) L=mid+1;
					else R=mid;
				}
				a[L]=i;
				for(int j=r+1;j<L;j++) pos.push(j);
				r=L;
			}
			else{
				int L=0,R=l-1;
				while(L<R){
					int mid=L+R>>1;
					if(Query(i,mid+1,r)==i) R=mid;
					else L=mid+1;
				}
				a[L]=i;
				for(int j=L+1;j<l;j++) pos.push(j);
				l=L;
			}
			continue;
		}
		if(r-l+1!=i||(l==0&&r==n-1)){
			int flag=0;
			if(l==0&&r==n-1) flag=-1;
			else flag=Query(i,l,r);
			if(flag!=i){
				a[pos.front()]=i;
				pos.pop();
				continue;
			}
		}
		int flag=0;
		if(r==n-1) flag=-1;
		else{
			if(l==0) flag=i;
			else{
				if(POS[i]==1) flag=i;
				else{
					flag=Query(i,0,r);
					POS[flag]=1;
				}
			}
		}
		if(id==11||id==12){
			if(flag==i) a[r+1]=i,r++;
			else a[l-1]=i,l--;
			continue;
		}
		if(flag==i){
			int j=r+1;
			while(j<n-1&&Query(i,l,j)==i) j++;
			a[j]=i;
			for(int k=r+1;k<j;k++) pos.push(k);
			r=j;
		}
		else{
			int j=l-1;
			while(j>0&&Query(i,j,r)==i) j--;
			a[j]=i;
			for(int k=j+1;k<l;k++) pos.push(k);
			l=j;
		}
	}
	ans.clear();
	for(int i=0;i<n;i++) ans.emplace_back(a[i]);
	for(int i=0;i<30000;i++) a[i]=-1;
	return ans;
}
