#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int l,r,mid,op0,que,l_r,now,fl;
map<int,int> mal,mar;
vector<int> vec{};
void init(int c, int t) {
	if(c==9||c==10){
		fl=1;
	}
    return ;
}
void pus(int l,int r,int x){
	for(int i=l;i<=r;i++){
		if(vec[i]==-1){
			vec[i]=x;
			return ;
		}
	}
}
void l_find(int n){
	if(now!=1&&r-l+1!=now){
		int cnt=0;
		if(mal[r]==0){
			cnt=query(0,r);
			mal[r]=cnt+1;
		}
		else{
			cnt=mal[r]-1;
		}
		if(cnt>now){
			que=cnt;
			pus(l+1,r-1,now);
			return ;
		}
	}
	if(r==n-2){
		vec[n-1]=now;
		que=1e8;
		r=n-1;
		return ;
	}
	for(int i=r+1;i<n;i+=2){
		int cnt=0;
		if(mal[i]==0){
			cnt=query(0,i);
			mal[i]=cnt+1;
		}
		else{
			cnt=mal[i]-1;
		}
		if(cnt>now){
			if(i==r+1){
				vec[i]=now;
				que=cnt;
				r=i;
				return ;
			}
			else{
				int cnt1=0;
				if(mal[i-1]==0){
					cnt1=query(0,i-1);
					mal[i-1]=cnt1+1;
				}
				else{
					cnt1=mal[i-1]-1;
				}
				if(cnt1>now){
					vec[i-1]=now;
					que=cnt1;
					r=i-1;
					return ;
				}
				else{
					vec[i]=now;
					que=cnt;
					r=i;
					return ;
				}
			}
		}
	}
	vec[n-1]=now;
	que=1e8;
	r=n-1;
}
void r_find(int n){
	if(now!=1&&r-l+1!=now){
		int cnt=0;
		if(mar[l]==0){
			cnt=query(l,n-1);
			mar[l]=cnt+1;
		}
		else{
			cnt=mar[l]-1;
		}
		if(cnt>now){
			que=cnt;
			pus(l+1,r-1,now);
			return ;
		}
	}
	if(l==1){
		vec[0]=now;
		que=1e8;
		l=0;
		return ;
	}
	for(int i=l-1;i>=0;i-=2){
		int cnt=0;
		if(mar[i]==0){
			cnt=query(i,n-1);
			mar[i]=cnt+1;
		}
		else{
			cnt=mar[i]-1;
		}
		if(cnt>now){
			if(i==l-1){
				vec[i]=now;
				que=cnt;
				l=i;
				return ;
			}
			else{
				int cnt1=0;
				if(mar[i+1]==0){
					cnt1=query(i+1,n-1);
					mar[i+1]=cnt1+1;
				}
				else{
					cnt1=mar[i+1]-1;
				}
				if(cnt1>now){
					vec[i+1]=now;
					que=cnt1;
					l=i+1;
					return ;
				}
				else{
					vec[i]=now;
					que=cnt;
					l=i;
					return ;
				}
			}
		}
	}
	vec[0]=now;
	que=1e8;
	l=0;
}
vector<int> perm(int n) {
	l=0,r=n-1;
	now=1;
	mal.clear();
	mar.clear();
	vec.clear();
	for(int i=1;i<=n;i++){
		vec.push_back(-1);
	}
	if(fl==0){
		while(l<=r){
			mid=l+r>>1;
			int cnt=query(0,mid);
			mal[mid]=cnt+1;
			if(cnt>0){
				r=mid-1;
				op0=mid;
				que=cnt;
			}
			else{
				l=mid+1;
			}
		}
	}
	else{
		op0=0;
		que=1;
	}
	l_r=-1;
	l=r=op0;
	vec[op0]=0;
	while(now<n){
		if(que>now){
			l_r=-l_r;
		}
		if(l_r==-1){
			l_find(n);
		}
		else{
			r_find(n);
		}
		now++;
	}
//	for(int i=0;i<n;i++){
//		cout<<vec[i]<<" ";
//	}
//	cout<<endl;
    return vec;
}
