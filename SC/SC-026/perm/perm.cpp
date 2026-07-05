#include<bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
using namespace std;
vector<int> a;set<int> S;
int L,R,cur,top,c,n,st[30005];
map<pii,int> mp;
inline int qry(int l,int r){
	r=min(r,n-1);
	l=max(l,0);
	pii x=make_pair(l,r);
	if(mp.count(x))return mp[x];
	return mp[x]=query(l,r);
}
void init(int _c,int t){c=_c;return;}
void assign(int l,int r,int L,int R){
	auto it=S.lower_bound(l);
	for(int i=L;i<=R;++i)
		a[st[++top]=*(it++)]=i;
	while(top)S.erase(st[top--]);
}
void solve(int l,int r){
	if(l==r){
		cur=1,L=R=l;
		assign(l,r,0,0);
		return ;
	}
	int mid=(l+r)>>1,x=qry(l,mid);
	x?solve(l,mid):solve(mid+1,r);
}
vector<int> perm(int _n) {
	a.resize(n=_n),mp.clear();
	mp[make_pair(0,n-1)]=n;
	for(int i=0;i<n;++i)S.insert(i);
	if(9<=c&&c<=10)L=R=0,cur=1;
	else solve(0,n-1);
	int B=3;
	if(9<=c&&c<=12)B=1;
	while(L!=0||R!=n-1){
		if(L>0&&qry(0,R)>cur){
			int i=L-B;
			for(;;i-=B)if(qry(i,R)>cur)break;
			i+=B-1;while(qry(i,R)<=cur)--i;				
			int p=qry(i,R);
			assign(i,i,cur,cur);
			assign(i,R,cur+1,p-1);
			L=i,cur=p;
		}
		else{
			int i=R+B;
			for(;;i+=B)if(qry(L,i)>cur)break;
			i-=B-1;while(qry(L,i)<=cur)++i;
			int p=qry(L,i);
			assign(i,i,cur,cur);
			assign(L,i,cur+1,p-1);
			R=i,cur=p;
		}
	}
    return a;
}