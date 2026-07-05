#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
const int N=1e6+5;
int C,T;int m;
struct node{
	int l=-1,r=-1,len=0;
}a[105];
int as[105];
int q[103][103];
vector<int> v;
void init(int c,int t){
	C=c,T=t;
	return ;
}
int query2(int l,int r){
	if(l==0&&r==m-1) return m+1;
	if(q[l][r]!=-1) return q[l][r];
	q[l][r]=query(l,r);
	return q[l][r];
}
std::vector<int> perm(int n){
//cin>>n;	
	v.clear();
	for(int i=0;i<=n;i++){
		a[i].l=a[i].r=0;a[i].len=0;as[i]=0;
	}
	m=n;
	memset(q,-1,sizeof q);	
	int l,r;l=r=0;
	int u;
	if(C==9||C==10){
		a[1].l=a[1].r=0;a[1].len=1;
	}else{
		u=query2(0,n/2-1); 
		if(u==0) l=n/2,r=n-1;
		else l=0,r=n/2-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query2(l,mid)) r=mid;
			else l=mid+1;
		}
		a[1].l=a[1].r=l;a[1].len=1;
	}
	int L,R;L=R=l;
	int pr=1;
	while(1){
		int uu;
		u=query2(0,R),uu=query2(L,n-1);
		if(u!=pr){
			int ll=0,rr=L-1,kp=u,s=0;
			while(ll<=rr){
				int mid=(ll+rr)>>1,k=query2(mid,R);
				if(k!=pr) ll=mid+1,s=mid,kp=k;
				else rr=mid-1;
			}
			a[kp].l=s,a[kp].r=R,a[kp].len=ll-R+1;
			L=s;pr=kp;
		}else{
			int ll=R+1,rr=n-1,kp=uu,s=0;
			while(ll<=rr){
				int mid=(ll+rr)>>1,k=query2(L,mid);
				if(k!=pr) rr=mid-1,s=mid,kp=k;
				else ll=mid+1;
			}
			a[kp].l=L,a[kp].r=s,a[kp].len=ll-L+1;
			R=s;pr=kp;
		}
	//	cout<<L<<" "<<R<<" "<<pr<<endl;
		if(R-L+1==n) break;
	}
	/*for(int i=0;i<=n;i++){
		cout<<a[i].l<<" "<<a[i].r<<" "<<i<<endl;
	}*/
	int th=1;
	int cnt=0,n0=a[1].l;
//	cout<<n0<<endl;
	as[a[1].l]=0;int p=2;
	int pre=1;
	while(cnt<n-1){
		while(a[p].len==0){
			p++;
		}
		int L=a[p].l,R=a[p].r;
		if(as[L]||L==n0) {
			as[R]=pre;
		/*	cout<<p<<endl;
			for(int i=0;i<n;i++){
				cout<<as[i]<<",";
			}
			cout<<endl;*/
			cnt++;
			for(int i=L;i<n0;i++){
				if(as[i]) continue;
				if(cnt+1>=p) break;
				as[i]=++cnt;
			}
			for(int i=R-1;i>n0;i--){
				if(i==n0||as[i]) continue;
				if(cnt+1>=p) break;
				as[i]=++cnt; 
			}
		
		}
		else {
			as[L]=pre;
		/*	cout<<p<<endl;
			for(int i=0;i<n;i++){
				cout<<as[i]<<",";
			}
			cout<<endl;*/
			cnt++;
			for(int i=R;i>n0;i--){
				if(i==n0||as[i]) continue;
				if(cnt+1>=p) break;
				as[i]=++cnt; 
			}
			for(int i=L+1;i<n0;i++){
				if(as[i]) continue;
				if(cnt+1>=p) break;
				as[i]=++cnt;
			}
		}
		pre=p;
	/*	cout<<p<<endl;
		for(int i=0;i<n;i++){
			cout<<as[i]<<" ";
		}
		cout<<endl;*/
		p++;
	}
	for(int i=0;i<n;i++) v.push_back(as[i]);
	return v;
}
