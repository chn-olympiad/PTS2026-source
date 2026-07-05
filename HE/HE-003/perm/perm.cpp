#include "perm.h"
#include<bits/stdc++.h>
#define IL inline
#define mp make_pair
#define pb push_back
#define rpt(a,b,c) for(int a=b;a<=c;a++)
#define tpr(a,b,c) for(int a=b;a>=c;a--)
using namespace std;
typedef long long LL;
int cid;
void init(int c,int t){cid=c;}
int gr(int x,int l,int r,int c){
	while(l<r){
		int mid=(l+r)>>1;
		if(query(x,mid)!=c)r=mid;
		else l=mid+1;
	}
	return l;
}
int gl(int x,int l,int r,int c){
	while(l<r){
		int mid=(l+r+1)>>1;
		if(query(mid,x)!=c)l=mid;
		else r=mid-1;
	}
	return l;
}
vector<int> perm(int n){
	vector<int> a;
	a.resize(n);
	rpt(i,0,n-1)a[i]=-1;
	int L,R,t,now=0,dt,ed=n-1;
	L=R=gr(0,0,n-1,0),a[L]=now++;
	while(L!=0||R!=n-1){
		if(query(L,n-1)!=now){
			t=gr(L,R+1,n-1,now);
			dt=query(L,t),a[t]=now++,R=t;
			rpt(i,L,R)if(now<dt&&a[i]==-1)a[i]=now++;
		}
		else{
			t=gl(R,0,L-1,now);
			dt=query(t,R),a[t]=now++,L=t;
			rpt(i,L,R)if(now<dt&&a[i]==-1)a[i]=now++;
		}
	}
	return a;
}
