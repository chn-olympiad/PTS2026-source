#include "bits/stdc++.h"
#include "perm.h"
int l,r,fl,i,j;
int a[30005];
void init(int c, int t){
	if(c==9||c==10) fl=1;
	return;
}
std::vector<int> perm(int n){
	int p1=0,p2=0;
	int wk=0;
	std::queue<int> q;
	while(wk<n){
		if(wk==0){
			if(fl==1){
				l=0;r=0;
			}else{
				l=0;r=n-1;
			}
			while(l<r){
				int mid=(l+r)>>1;
				int val=query(l,mid);
				if(val>0) r=mid;
				else l=mid+1;
			}
			p1=l;p2=l;
			a[p1]=0;
			wk++;
		}else{
			int flag=0,op=0;
			if(p1==0){
				flag=2;
			}else if(p2==n-1){
				flag=1;
			}else{
				op=query(0,p2);
				if(op>wk) flag=1;
				else flag=2;
			}
			if(flag==1){
				l=0;r=p1-1;
				int lasp=-1,lasv=0;
				while(l<r){
					int mid=(l+r)>>1;
					int newv=query(mid+1,p2);
					if(newv>wk){
						lasp=mid+1;lasv=newv;
						l=mid+1;
					}else{
						r=mid;
					}
				}
				a[l]=wk;
				if(l==0){
					if(p2==n-1) lasv=n;
					else lasv=op;
				}else if(lasp!=l){
					lasp=l;
					lasv=query(l,p2);
				}
				for(i=l+1;i<p1;i++){
					q.push(i);
				}
				for(i=wk+1;i<lasv;i++){
					int id=q.front();
					a[id]=i;
					q.pop();
				}
				p1=l;
				wk=lasv;
			}else{
				l=p2+1;r=n-1;
				int lasp=-1,lasv=0;
				while(l<r){
					int mid=(l+r)>>1;
					int newv=query(p1,mid);
					if(newv>wk){
						lasp=mid;lasv=newv;
						r=mid;
					}else{
						l=mid+1;
					}
				}
				a[l]=wk;
				if(p1==0&&l==n-1){
					lasv=n;
				}else if(lasp!=l){
					lasp=l;
					lasv=query(p1,l);
				}
				for(i=p2+1;i<l;i++){
					q.push(i);
				}
				for(i=wk+1;i<lasv;i++){
					int id=q.front();
					a[id]=i;
					q.pop();
				}
				p2=l;
				wk=lasv;
			}
		}
	}
	std::vector<int> ans;
	for(i=0;i<n;i++){
		ans.push_back(a[i]);
	}
	return ans;
}
