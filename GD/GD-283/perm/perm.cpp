#include<bits/stdc++.h>
#include"perm.h"
//#define int long long
using namespace std;
const int MAXN=30005,mod=998244353,inf=0x3f3f3f3f;
typedef long long ll;
typedef pair<int,int> pir;
int id,T;
void init(int c,int t){
	id=c,T=t;
}
//int qquery(int l,int r){
////	cerr<<l<<", "<<r<<"\n";
//	return query(l,r);
//}
#define qquery query
struct SegTree{
	int l,r,v;
}t[MAXN<<2];
inline void pushup(int x){
	t[x].v=min(t[x<<1].v,t[x<<1|1].v);
}
void bt(int x,int l,int r){
	t[x].l=l,t[x].r=r,t[x].v=-1;
	if(l==r)
		return ;
	int mid=(l+r)>>1;
	bt(x<<1,l,mid);
	bt(x<<1|1,mid+1,r);
}
int tquery(int x,int p){
	if(t[x].l==t[x].r)
		return t[x].v;
	int mid=(t[x].l+t[x].r)>>1;
	if(p<=mid)
		return tquery(x<<1,p);
	else
		return tquery(x<<1|1,p);
}
bool upd(int x,int l,int r,int w){
	if(l>r)
		return 0;
	if(t[x].v>=0)
		return 0;
	if(t[x].l==t[x].r){
		t[x].v=w;
		return 1;
	}
	int mid=(t[x].l+t[x].r)>>1;
	if(l<=mid){
		if(upd(x<<1,l,r,w)){
			pushup(x);
			return 1;
		}
	}
	if(mid<r){
		if(upd(x<<1|1,l,r,w)){
			pushup(x);
			return 1;
		}
	}
	return 0;
}
vector<int> perm(int n){
	bt(1,1,n);
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(!qquery(l,mid))
			l=mid+1;
		else
			r=mid;
	}
//	cerr<<"got 0 at "<<r<<"\n";
	int tl=r,tr=r;
	upd(1,r+1,r+1,0);
	int last=1;
	for(int i=1;i<n;i++){
//		cerr<<"now wanna got "<<i<<" with ["<<tl<<", "<<tr<<"]\n";
		if(tl==0&&tr==n-1){
			upd(1,1,n,i);
			continue;
		}
		if(!~last)
			last=qquery(tl,tr);
		if(last>i){
			upd(1,tl+1,tr+1,i);
			continue;
		}
		int possible_left=-1,possible_right=-1;
		if(tl>0){
			l=0,r=tl-1;
			while(l<r){
				int mid=(l+r+1)>>1;
				if(qquery(mid,tr)>i)
					l=mid;
				else
					r=mid-1;
			}
			if(qquery(l,tr)>i)
				possible_left=l;
		}
		if(tr<n-1){
			l=tr+1,r=n-1;
			while(l<r){
				int mid=(l+r)>>1;
				if(qquery(tl,mid)>i)
					r=mid;
				else
					l=mid+1; 
			}
			if(qquery(tl,r)>i)
				possible_right=r;
		}
		if(!~possible_left){
			tr=possible_right;
			upd(1,tr+1,tr+1,i);
		}else{
			tl=possible_left;
			upd(1,tl+1,tl+1,i);
		}
		last=-1; 
	}
	vector<int> ans;
	for(int i=1;i<=n;i++)
		ans.emplace_back(tquery(1,i));
//	cerr<<"got ans: ";
//	for(int i:ans)
//		cerr<<i<<" ";
//	cerr<<"\n";
	return ans;
}
