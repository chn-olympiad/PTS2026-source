#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long LL;
typedef pair<int,int> PII;
const int N=3e4+5;
int Cn,Tn,hd,tl,q[N],Vn;
unordered_map<int,unordered_map<int,int> >mp;
void init(int c,int t){Cn=c,Tn=t;}
int Query(int l,int r){
	if(mp[l].count(r))return mp[l][r];
	return mp[l][r]=query(l,r);
}
#define mid ((l+r)>>1)
int Find0(int l,int r){
	if(l==r)return l;
	int res=Query(l,mid);
	if(res)return Find0(l,mid);
	return Find0(mid+1,r);
}
#undef mid
PII gL(int l,int r,int x){
	if(Cn>=11&&Cn<=12){
		for(int i=l-1;i>=0;i--){
			int q=Query(i,r);
			if(q!=x)return make_pair(q,i);
		}
		return make_pair(-1,-1);
	}
	int L=0,R=l-1,res=0;
	while(L<=R){
		int mid=(L+R)>>1;
		int q=Query(mid,r);
		if(q!=x)res=mid,L=mid+1;
		else R=mid-1;
	}
	return make_pair(Query(res,r),res);
}
PII gR(int l,int r,int x){
	int n=Vn;
	if(Cn>=11&&Cn<=12){
		for(int i=r+1;i<n;i++){
			int q=Query(l,i);
			if(q!=x)return make_pair(q,i);
		}
		return make_pair(-1,-1);
	}
	int L=r+1,R=n-1,res=n-1;
	while(L<=R){
		int mid=(L+R)>>1;
		int q=Query(l,mid);
		if(q!=x)res=mid,R=mid-1;
		else L=mid+1;
	}
	return make_pair(Query(l,res),res);
}
PII Find(int l,int r,int x){
	int ql=Query(0,r);
	if(ql!=x)return gL(l,r,x);
	return gR(l,r,x);
}
vector<int> perm(int n){
	mp.clear();hd=1,tl=0;
	vector<int>ans;Vn=n;
	for(int i=0;i<n;i++)
		ans.emplace_back(0);
	int pos0=Find0(0,n-1),L=pos0,R=pos0;
	int x=0;
	while(L!=0||R!=n-1||x!=n-1){
		PII res=Find(L,R,x+1);
		int now=x+1,y=res.first-1;
		ans[res.second]=x+1;
		if(res.second<L){
			for(int i=res.second+1;i<L;i++){
				if(now+1<=y)ans[i]=++now;
				else q[++tl]=i;
			}
			while(now+1<=y&&hd<=tl)
				ans[q[hd++]]=++now;
			L=res.second;
		}
		else {
			for(int i=R+1;i<res.second;i++){
				if(now+1<=y)ans[i]=++now;
				else q[++tl]=i;
			}
			while(now+1<=y&&hd<=tl)
				ans[q[hd++]]=++now;
			R=res.second;
		}
		x=y;
	}
	return ans;
}
