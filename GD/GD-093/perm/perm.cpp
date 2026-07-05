#include<bits/stdc++.h>
#include "perm.h"
#define pb push_back
using namespace std;
const int N=3e4+5,v=3e4;
int l,r,f[N],ans[N],skk[N],top,now,pos,ok,ok2;
unordered_map<int,int> vis[N],mp[N];
void init(int c,int T){
	if(c==9||c==10) ok=1;
	if(c==11||c==12) ok2=1;
	return;
}
int query(int l,int r);
int q(int l,int r){
	--l; --r;
	if(vis[l].count(r)) return mp[l][r];
	mp[l][r]=query(l,r); vis[l][r]=1;
	return mp[l][r];
}
void mvl(int i){
	while(1){
		l--; now=q(l,r);
		if(now>i) return ans[l]=i,void();
		else skk[++top]=l;
	}
}
void mvr(int i){
	while(1){
		r++; now=q(l,r);
		if(now>i) return ans[r]=i,void();
		else skk[++top]=r;
	}
}
void clr(){
	if(top) assert(0);
	for(int i=0;i<=v;i++) mp[i].clear(),vis[i].clear();
}
std::vector<int> perm(int n){
	clr();
	if(ok2){
		int kk=0;
		for(int i=n;i;i--){
			ans[i]=q(1,i-1);
			if(ans[i]==0){
				kk=i; break;
			}
		}
		for(int i=1;i<kk;i++)
			ans[i]=q(i+1,n);
	}
	else{
		l=1,r=n;
		if(!ok){
			while(l<=r){
				int mid=l+r>>1;
				if(q(1,mid)) r=mid-1;
				else l=mid+1;
			}	
		}
		else l=1;
		r=pos=l; now=1; ans[pos]=0;
		if(pos<=n/2){
			for(int i=1;i<n;i++){
				if(q(l,n)>i&&now<=i) mvr(i);
				else if(q(l,n)<=i) mvl(i);
				else ans[skk[top--]]=i;
			}
		}
		else{
			for(int i=1;i<n;i++){
				if(q(1,r)>i&&now<=i) mvl(i);
				else if(q(1,r)<=i) mvr(i);
				else ans[skk[top--]]=i;
			}
		}	
	}
	vector<int> out; out.clear();
	for(int i=1;i<=n;i++) out.pb(ans[i]);
	return out;
}
