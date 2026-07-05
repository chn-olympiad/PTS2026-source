#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t){
	return ;
}
struct node{
	int id,l,r;
};
vector<node> np;
int l,r,res,a[30005];
vector<int> ans;
bool cmp(node x,node y){
	return x.r-x.l<y.r-y.l;
} 
vector<int> perm(int n){
	np.clear();
	int L=0,R=n-1;
	for(int i=L;i<=R;i++)a[i]=0;
	l=0,r=R,res=R;
	while(l<=r){
		int mid=(l+r)/2;
		if(query(l,mid)){
			res=mid;
			r=mid-1;	
		}
		else{
			l=mid+1;
		}
	}
	query(1,1);
	ans.clear();
	l=res,r=res;
	a[l]=-1;
	res=1;
	for(int i=1;i<=R;i++){ 
		if(query(l,r)>i){ 
			np.push_back((node){i,l,r});
			continue;
		}
		if(query(l,R)>i){
			int ll=r+1,rr=R,res1=-1;
			while(ll<=rr){
				int mid=(ll+rr)/2;
				if(query(l,mid)>i){//дк 
					rr=mid-1;
					res1=mid;
				} 
				else{
					ll=mid+1;
				}
			}
			if(res1>=0){
				a[res1]=i;
				r=res1;
				continue;
			}
		}
		else{
			int ll=L,rr=l-1,res1=-1;
			while(ll<=rr){
				int mid=(ll+rr)/2;
				if(query(mid,r)>i){//дк 
					ll=mid+1;
					res1=mid;
				} 
				else{
					rr=mid-1;
				}
			}
			if(res1>=0){
				a[res1]=i;
				l=res1;
				continue;
			}
		}
	}
	int len=np.size();
	if(len>0){
		priority_queue<int> q;
		int lstl=np[0].l,lstr=np[0].r;
		for(int i=lstl;i<=lstr;i++){
			if(a[i]==0){
				q.push(i);
			}
		}
		if(q.empty()){
			return ans;
		}
		a[q.top()]=np[0].id;q.pop();
		for(int i=1;i<len;i++){
			node qwq=np[i];
			if(qwq.l<lstl){
				for(int i=qwq.l;i<lstl;i++){
					if(a[i]==0){
						q.push(i);
					}
				}
			}
			if(qwq.r>lstr){
				for(int i=lstr+1;i<=qwq.r;i++){
					if(a[i]==0){
						q.push(i);
					}
				}
			}
			if(q.empty()){
				return ans;
			}
			a[q.top()]=qwq.id;q.pop();
			lstl=qwq.l,lstr=qwq.r;
		}
	}
	for(int i=L;i<=R;i++){
		if(a[i]==-1){
			ans.push_back(0);
		}	
		else{
			ans.push_back(a[i]); 
		}
	}
	return ans;
}

