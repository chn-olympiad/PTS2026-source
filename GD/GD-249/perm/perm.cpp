#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c,t,n;
void init(int _c, int _t){
	c=_c,t=_t;
}
namespace sol{
	const int N=3e4+5;
	int qz[N],hz[N],a[N],b[N];
	vector<int> solve(){
		for(int i=0;i<n;i++) qz[i]=hz[i]=0;
		int okp=0;
		for(int i=n-2;i>=0;i--){
			qz[i]=query(0,i);
			if(!qz[i]){okp=i+1;break;}
		}
		for(int i=1;i<=okp;i++) hz[i]=query(i,n-1);
		qz[n-1]=hz[0]=n;
		for(int i=0;i<n;i++) a[i]=-1,b[i]=0;
		int p=0,l,r;
		for(int i=0;i<n-1;i++){
			if(qz[i]<qz[i+1]) a[i+1]=qz[i],b[a[i+1]]=1;
		}
		for(int i=1;i<n;i++){
			if(hz[i]<hz[i-1]) a[i-1]=hz[i],b[a[i-1]]=1;
		}
		for(int i=0;i<n;i++) if(!a[i]) p=l=r=i;
		int pl=p,pr=p;
		while(pl>0&&a[pl-1]!=-1) pl--;
		while(pr<n-1&&a[pr+1]!=-1) pr++;
		l=pl-1,r=pr+1;
		while(l>=0&&a[l]==-1) l--;
		while(r<n&&a[r]==-1) r++;
		for(int i=0;i<n;i++){
			if(b[i]) continue;
			if(l>=0&&l<pl-1&&i>a[l]){
				a[--pl]=i;
				if(l==pl-1){
					pl=l;
					while(pl>0&&a[pl-1]!=-1) pl--;
					l=pl-1;
					while(l>=0&&a[l]==-1) l--;
				}
			}
			else if(r<n&&r>pr+1&&i>a[r]){
				a[++pr]=i;
				if(r==pr+1){
					pr=r;
					while(pr<n-1&&a[pr+1]!=-1) pr++;
					r=pr+1;
					while(r<n&&a[r]==-1) r++;
				}
			}
		}
		vector<int> an(n);
		for(int i=0;i<n;i++) an[i]=a[i];
		return an; 
	}
}
std::vector<int> perm(int _n){
	n=_n;
	return sol::solve();
}
