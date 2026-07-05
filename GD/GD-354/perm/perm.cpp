#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
//query(l,r)  ·µ»Ø l~r µÄ mex 
const int N=30005;
int q[N],h[N],ans[N],fl[N];
int C,T;
struct node{int l,r,d;}a[N];
bool cmp(node x,node y){
	if(x.r-x.l+1!=y.r-y.l+1) return x.r-x.l+1<y.r-y.l+1;
	return x.d<y.d;
}
void init(int c,int t){
	C=c,T=t;
	return;
}
vector<int> perm(int n){
	memset(q,0,sizeof(q));
	memset(h,0,sizeof(h));
	memset(fl,0,sizeof(fl));
	memset(ans,0,sizeof(ans));
	for(int i=0;i<N;i++){a[i]={1,n,i};}
	if(C==9||C==10){
		for(int i=1;i<=n;i++){
			q[i]=query(0,i-1);
			h[i]=0;
			ans[i]=0;
		}h[1]=n;
	}else{
		for(int i=1;i<=n;i++){
			q[i]=query(0,i-1);
			h[i]=query(i-1,n-1);
			ans[i]=0;
		}
	}
	for(int i=1;i<=n;i++){
		if(q[i]!=q[i-1]){
			for(int j=q[i-1];j<q[i];j++){
				a[j].r=i;
			}
			ans[i]=q[i-1]+1;
			fl[ans[i]-1]=1;
		}
		if(h[i]!=h[i+1]){
			for(int j=h[i+1];j<h[i];j++){
				a[j].l=i;
			}
			ans[i]=h[i+1]+1; 
			fl[ans[i]-1]=1;
		}
	}
	sort(a,a+n,cmp);
	for(int i=0;i<n;i++){
		if(fl[a[i].d]) continue;
		for(int j=a[i].l;j<=a[i].r;j++){
			if(!ans[j]){
				ans[j]=a[i].d+1;
				break;
			}
		}
	}
//	cerr<<"me:\n";
//	for(int i=1;i<=n;i++){
//		cerr<<setw(3)<<q[i]<<" ";
//	}cerr<<'\n';
//	for(int i=1;i<=n;i++){
//		cerr<<setw(3)<<h[i]<<" ";
//	}cerr<<'\n';
//	for(int i=0;i<n;i++){
//		cerr<<setw(3)<<a[i].d<<" ";
//	}cerr<<'\n';
//	for(int i=0;i<n;i++){
//		cerr<<setw(3)<<a[i].l<<" ";
//	}cerr<<'\n';
//	for(int i=0;i<n;i++){
//		cerr<<setw(3)<<a[i].r<<" ";
//	}cerr<<'\n';
//	for(int i=1;i<=n;i++){
//		cerr<<setw(3)<<ans[i]-1<<" ";
//	}cerr<<'\n';
	vector<int> re;
	for(int i=1;i<=n;i++){
		re.push_back(ans[i]-1);
	}
	return re;
}
