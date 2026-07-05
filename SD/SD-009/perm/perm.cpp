#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int cc;
void init(int c,int t){
	cc=c;
	return ;
}
pair<int,int> get(int l,int r,int k,int nn){
	if(0<l){
		if(query(0,r)>k){
			if(l==1) return {0,r};
			else{
				int L=0,R=l-1;
				while(L<R){
					int mid=(L+R+1)>>1;
					int x=query(mid,r);
					if(x>k) L=mid;
					else R=mid-1;
				}
				return {L,r};
			}
		}
		else{
			if(r==nn-2) return {l,nn-1};
			else{
				int L=r+1,R=nn-1;
				while(L<R){
					int mid=(L+R)>>1;
					int x=query(l,mid);
					if(x>k) R=mid;
					else L=mid+1;
				}
				return {l,R};
			}
		}
	}
	else{
		int L=r+1,R=nn-1;
		while(L<R){
			int mid=(L+R)>>1;
			int x=query(l,mid);
			if(x>k) R=mid;
			else L=mid+1;
		}
		return {l,R};
	}
}
pair<int,int>ans[N];
std::vector<int> perm(int n){
	int l=0,r=n-1,L,R;
	if(cc==9||cc==10){
		l=r=0;
	}
	else{
		while(l<r){
			int mid=(l+r)>>1;
			int x=query(l,mid);
			if(x>0) r=mid;
			else l=mid+1;
		}
	}
	ans[0]={l,l};
	int a=l;
	l=0,r=n-1;
	int x=query(l,a);
	if(x>1){
		r=a-1;
		while(l<r){
			int mid=(l+r+1)>>1;
			int x=query(mid,a);
			if(x>1) l=mid;
			else r=mid-1;
		}
		L=l,R=a;
		ans[1]={l,l};
	}
	else{
		l=a+1;
		while(l<r){
			int mid=(l+r)>>1;
			int x=query(a,mid);
			if(x>1) r=mid;
			else l=mid+1;
		}
		L=a,R=l;
		ans[1]={l,l};
	}
	for(int i=2;i<n;i++){
		if(query(L,R)>i){
			ans[i]={L,R};
		}
		else{
			pair<int,int> w=get(L,R,i,n);
			if(L==w.first) ans[i]={w.second,w.second};
			else ans[i]={w.first,w.first};
			L=w.first,R=w.second;
		}
	}
	vector<int>res(n);
	set<int>s;
	for(int i=0;i<n;i++) s.insert(i);
	for(int i=0;i<n;i++){
		if(ans[i].first==ans[i].second){
			res[ans[i].first]=i;
			s.erase(ans[i].first);
		}
		else{
			int pp=*s.lower_bound(ans[i].first);
			res[pp]=i;
			s.erase(pp);
		}
	}
	return res;
}
