#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

const int N=3e4+5;

struct number{
	int l,r;
}a[N];

map<pair<int,int>,int>q;

void init(int c,int t){return;}
int ask(int l,int r){
	if(q[{l,r}])return q[{l,r}]-1;
	int Q=query(l,r);
	q[{l,r}]=Q+1;
	return Q;
}
std::vector<int> perm(int n){
	q.clear();
	vector<int>res(n);
	for(int i=0;i<n;i++){
		res[i]=-1;
		a[i].l=a[i].r=-1;
	}
	q[{0,n-1}]=n+1;
	int l=0,r=n-1;
	while(l<r){
		int mid=l+r>>1;
		if(ask(l,mid)>0)r=mid;
		else l=mid+1;
	}
	a[0]={l,l};
	for(int i=1;i<n;i++){
		if(a[i].l!=-1)continue;
		if(ask(0,r)>i){
			int L=0,R=l-1;
			while(L<R){
				int mid=L+R+1>>1;
				if(ask(mid,r)>i)L=mid;
				else R=mid-1;
			}
			a[i]={L,L};
			for(int j=i+1;j<ask(L,r);j++)a[j]={L+1,r-1};
			l=L;
		}else{
			int L=r+1,R=n-1;
			while(L<R){
				int mid=L+R>>1;
				if(ask(l,mid)>i)R=mid;
				else L=mid+1;
			}
			a[i]={R,R};
			for(int j=i+1;j<ask(l,R);j++)a[j]={l+1,R-1};
			r=R;
		}
	}
	for(int i=0;i<n;i++){
		for(int j=a[i].l;j<=a[i].r;j++){
			if(res[j]==-1){
				res[j]=i;
				break;
			}
		}
	}
	return res;
}
