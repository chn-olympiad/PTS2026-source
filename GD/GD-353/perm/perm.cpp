#include "perm.h"
#include <bits/stdc++.h>
/*提交部分如下 */
const int N=3e4+9;
int pre[N],nxt[N];
int Ask(std::vector<int> w,int n) {
    std::vector<int> s(n);
    for (int x: w) s[x] = 1;
    for (int i = 0; i < n; i++) if (!s[i]) return i;
    return n;
}
int Query(int l, int r,std::vector<int>p,int n) {
    return Ask(std::vector<int>(p.begin() + l, p.begin() + r + 1),n);
}
int C,T;
void init(int c, int t) {
	C=c,T=t;
    return;
}
int Get[109][109];
std::vector<int> Sub1(int n){
	int res[109];
	memset(Get,0,sizeof(Get));
	memset(res,0,sizeof(res));
	std::vector<int>r;
	for(int i=0;i<n;i++) res[i]=i;
	for(int i=0;i<n;i++) for(int j=i;j<n;j++) Get[i][j]=query(i,j);
	do{
		r.clear();
		for(int i=0;i<n;i++) r.push_back(res[i]);
		bool flg=1;
		for(int i=0;i<n;i++) for(int j=i;j<n;j++) if(Query(i,j,r,n)!=Get[i][j]) flg=0;
		if(flg){
			return r;
		}
	}while(std::next_permutation(res,res+n));
}
int st[N];
std::vector<int> Sub2(int n,int x){
	std::vector<int>res;
	int l=x,r=x,s=1;
	for(int i=1;i<n;i++){
		if(l==0) r++,res[r]=i;
		else if(r==n-1) l--,res[l]=i;
		else{
			if(query(l-1,r)==s) r++,res[r]=i;
			else l--,res[l]=i;
		}
	}
	return res;
}
std::vector<int>ls;
bool cnt[N];
int r0[N],rn[N];
void del(int now){
	pre[nxt[now]]=pre[now];
	nxt[pre[now]]=nxt[now];
}
void Ins(int l,int r,int x,int y,int zr,std::vector<int> &res){
	int now=x;
	while(cnt[now]) now++;
	for(int i=l;i<=r;i++){
		if(now>y) break;
		if(!res[i]&&i!=zr){
			res[i]=now,cnt[now]=1;
			del(now);
			now=nxt[now];
		}
	}
}
std::vector<int> Sub_sol(int n,int x){
	int lst=query(0,x);
	std::vector<int>res;
	res.resize(n);
	ls.clear();
	memset(cnt,0,sizeof(cnt));
	for(int i=1;i<=n;i++) pre[i]=i-1,nxt[i]=i+1;
	cnt[0]=1;
	res[x]=0;
	for(int i=x+1;i<n;i++){
		int s=query(0,i);
		r0[i]=s;
		if(s!=lst) res[i]=lst,cnt[lst]=1,del(lst);
		lst=s;
	}
	lst=query(x,n-1);
	for(int i=x-1;i>=0;i--){
		int s=query(i,n-1);
		rn[i]=s;
		if(s!=lst) res[i]=lst,cnt[lst]=1,del(lst);
		lst=s;
	}
	for(int i=x+1;i<n;i++){
		int s=r0[i];
		if(s!=lst) Ins(x,i,lst+1,s-1,x,res);
		lst=s;
	}
	lst=rn[n-1];
	for(int i=x-1;i>=0;i--){
		int s=rn[i];
		if(s!=lst) Ins(i,x,lst+1,s-1,x,res);
		lst=s;
	}
	for(int i=0;i<n;i++) if(!res[i]&&i!=x) ls.push_back(i);
	int tot=0;
	return res;
}
std::vector<int> perm(int n) {
	std::vector<int>res;
	res.resize(n);
	for(int i=0;i<n;i++) res[i]=-1;
	if(C<=4){
		return Sub1(n);
	}
	int x=0;
	if(C!=9&&C!=10){
    	int l=0,r=n;
		while(l+1<r){
			int mid=(l+r)>>1;
		 	if(query(l,mid)) r=mid;
		 	else l=mid;
		}
		if(query(l,l)) x=l;
		else x=r;
	}
	if(C>=11&&C<=12){
		return Sub2(n,x);
	}
	res[x]=0;
	return Sub_sol(n,x);
}
/*结束*/ 
//85?对我来说还不错（如果不CE） 
//是时候换题了，浪费了太久时间
//11:43 
//感觉像签到
//如果全都100，那也是技不如人 
