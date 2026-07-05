#include<bits/stdc++.h>
#include "perm.h"
#define x0 x_0
#define x1 x_1
#define y0 y_0
#define y1 y_1
#define yn y_n
#define j0 j_0
#define j1 j_1
#define jn j_n
#define k0 k_0
#define k1 k_1
#define d0 d_0
#define d1 d_1
#define LL long long
#define LD long double
#define Big __int128
#define STR string
#define US unsigned
#define ZPB push_back
#define ZPF push_front
#define PPB pop_back
#define PPF pop_front
#define next NXTNXT
#define UPB upper_bound
#define LWB lower_bound
#define mem(x,val) memset(x,val,sizeof(x))
using namespace std;
vector<int> ans;
struct node{int l,r;bool operator < (const node &o)const{return (l^o.l ? l<o.l : r<o.r);};};
map<node,int> mp;
int C;
void init(int c,int t){
	C=c;
	return ;
}
int qry(int l,int r){
	if(mp.count((node){l,r})) return mp[(node){l,r}];
	return query(l,r);
}
int fa[30010];
int find(int x) {return (fa[x]==x ? x : fa[x]=find(fa[x]));}
void merge(int x,int y){
	x=find(x),y=find(y);
	if(x==y) return ;
	fa[x]=y;
	return ;
}
mt19937 Rand(time(0));
std::vector<int> perm(int n){
	ans.clear(),mp.clear(),ans.resize(n,-1),mp[(node){0,n-1}]=n;
	for(int i=0;i<=n;++i) fa[i]=i;
	int l=0,r=n-1;
	if(C>=9 && C<=10) l=r=0;
	else{
		while(l<r){
			int mid=(l+r)>>1,val=query(l,mid);
			mp[(node){l,mid}]=val;
			if(val>=1) r=mid;
			else l=mid+1;
		}
	}
	// p[l]=0
	ans[l]=0,merge(l,l+1);
	if(C>=11 && C<=12){
		int now=1;
		while(l!=0 || r!=n-1){
			if(!l) ans[++r]=now;
			else if(r==n-1) ans[--l]=now;
			else if(qry(l,r+1)>now) ans[++r]=now;
			else ans[--l]=now;
			++now;
		}
		return ans;
	}
	int kL=0,kR=0,now=1;
	while(l!=0 || r!=n-1){
		kL=kR=0;
		int tag=0;
		if(l){
			int rd=(Rand()&1),val=-1;
			if(rd) val=qry(0,r),mp[(node){0,r}]=val,tag=(val==now);
			else if(r==n-1) tag=0;
			else val=qry(l,n-1),mp[(node){l,n-1}]=val,tag=(val>now);
		}
		if(!l || tag){
			// kR ++
			while(true){
				++kR;
				int val=qry(l,r+kR);
				if(val>now){
					int x=find(r+kR);
					ans[x]=now,++now,merge(x,x+1),x=find(l);
					while(x<=r+kR && now<val) ans[x]=now,++now,merge(x,x+1),x=find(x);
					r+=kR;
					break;
				}
			}
		}else{
			// kL ++
			while(true){
				++kL;
				int val=qry(l-kL,r);
				if(val>now){
					int x=find(l-kL);
					while(x<=r && now<val) ans[x]=now,++now,merge(x,x+1),x=find(x);
					l-=kL;
					break;
				}
			}
		}
	}
	return ans;
}

/*
input1:

0 1
6
4 2 3 5 0 1

output1:

??????
*/
