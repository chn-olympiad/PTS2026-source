#include<bits/stdc++.h>
#define ll long long
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define _rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=200005,M=61;
int __,_,n,k,l,r,a[N],ans,res[N],mn;
char c[N];
inline void ckmax(int& x,int y){x=max(x,y);}
inline int cmp(int l,int r){
	rep(o,l,l+min(n-1,r-l)){
		if(a[o]<a[M+(o-l)]) return 1;
		else if(a[o]>a[M+(o-l)]) return 0;
	}
	return (r-l)<(n-1);
}
inline void addfront(int x){
	a[--l]=x;
	rep(o,l,r) ans+=cmp(l,o);
}
inline void addback(int x){
	a[++r]=x;
	rep(o,l,r) ans+=cmp(o,r);
}
inline void delfront(){
	rep(o,l,r) ans-=cmp(l,o);
	l++;
}
inline void delback(){
	rep(o,l,r) ans-=cmp(o,r);
	r--;
}
inline void modify(int x){
	rep(o1,l,r) rep(o2,l,r) if(o1<=x && x<=o2) ans-=cmp(o1,o2);
	a[x]^=1;
	rep(o1,l,r) rep(o2,l,r) if(o1<=x && x<=o2) ans+=cmp(o1,o2);
}
inline void dfs1(){
	if(r-l>=mn || ans>k) return;
	if(ans==k){
		mn=r-l;
		rep(o,1,mn+1) res[o]=a[l+o-1];
		return;
	}
	addback(0);
	dfs1();
	delback();
	addback(1),addback(0);
	dfs1();
	delback(),delback();
}
inline void dfs2(int cur){
	if(ans==k){
		mn=r-l;
		rep(o,1,mn+1) res[o]=a[l+o-1];
		return;
	}
	if(cur>r) return;
	if(cur==61) cur+=n;
	dfs2(cur+1);
	int tmp=ans;
	modify(cur);
	dfs2(cur+1);
	ans=tmp,a[cur]^=1;
}
inline void solve(){
	scanf("%d%d%s",&n,&k,c+1),ans=0;
	l=61,r=60+n,mn=2e9;
	int flg=0;
	rep(o,l,r) a[o]=c[o-60]-'0',ckmax(flg,a[o]);
	rep(o1,l,r) rep(o2,o1,r) ans+=cmp(o1,o2);
	if(ans>k) return puts("Impossible"),void();
	if(!flg){
		if(n==1 && ans!=k) return puts("Impossible"),void(); 
		while(ans+60<k) addback(0);
		dfs1();
		rep(o,1,mn+1) printf("%d",res[o]);
		puts("");
		return;
	}
	while(ans<k) addfront(0);
	int n2=0;
	while(n2<=15){
		delfront();
		while(ans<k) addback(0);
		if(ans>=k){
			dfs2(max(l,53));
			if(mn!=2e9){
				rep(o,1,mn+1) printf("%d",res[o]);
				puts("");
				return;
			}
		}
		n2++;
	}
	puts("Impossible");
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&__,&_);
	while(_--) solve();
	return 0;
}
