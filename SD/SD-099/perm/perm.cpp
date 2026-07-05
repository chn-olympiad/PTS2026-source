#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
//#define int long long
#define lowbit(x) (x&(-x))
const int N=3e4+10;
int cl=0;
void init(int c,int t){cl=c;}
//int query(int l,int r);
int len,pos[N],vis[N],c[N],qlv[N],qrv[N];vector<int>ans;
void modify(int x,int k){for(;x<=len;x+=lowbit(x)) c[x]+=k;}
int qvis(int x){int res=0;for(;x;x^=lowbit(x)) res+=c[x];return res;}
int qvis(int l,int r){return qvis(r)-qvis(l-1);}
int qly(int x){return qlv[x]==len+1?qlv[x]=query(0,x):qlv[x];}
int qry(int x){return qrv[x]==len+1?qrv[x]=query(x,len-1):qrv[x];}
void queryl(int l,int r,int val){//cout<<1<<" "<<l<<" "<<r<<" "<<val<<endl;
	if(r<l) return ;
	if(l==r) return pos[val]=l,vis[l]=val,modify(l+1,1),void();
	int mid=l+r>>1;
	if(qry(mid+1)>val) queryl(mid+1,r,val);
	else queryl(l,mid,val);
}void queryr(int l,int r,int val){//cout<<"2"<<" "<<l<<" "<<r<<" "<<val<<endl;
	if(r<l) return ;
	if(l==r) return pos[val]=l,vis[l]=val,modify(l+1,1),void();
	int mid=l+r>>1;
	if(qly(mid)>val) queryr(l,mid,val);
	else queryr(mid+1,r,val);
}
std::vector<int>perm(int n){
	int l=n-1,r=0;len=n;
	for(int i=1;i<=n;i++) c[i]=0;
	for(int i=0;i<n;i++) qlv[i]=qrv[i]=n+1;
	qlv[n-1]=qrv[0]=n;
	if(cl==9||cl==10) for(int i=1;i<n;i++) qrv[i]=0;
	for(int i=0;i<n;i++){
		if(i==0){
			int mid=n-1>>1;
			if(qly(mid)) queryl(0,mid,0);
			else queryr(mid+1,n-1,0);
		}else if(qry(l)<=i) queryl(0,l-1,i);
		else if(qly(r)<=i) queryr(r+1,n-1,i);
		else{
			int pl=l,pr=r;
			while(pl!=pr){
				int mid=pl+pr>>1;//cout<<pl<<" "<<pr<<" "<<mid<<endl;
				if(qvis(pl+1,mid+1)!=mid-pl+1) pr=mid;
				else pl=mid+1;
			}modify(pl+1,1);pos[i]=pl;vis[pl]=i;
		}while(pos[i]<l) qrv[l--]=i;
		while(pos[i]>r) qlv[r++]=i;
	}ans.clear();for(int i=0;i<n;i++) ans.push_back(vis[i]);
	return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -Wall
1 1
6
4 2 3 5 0 1

*/
