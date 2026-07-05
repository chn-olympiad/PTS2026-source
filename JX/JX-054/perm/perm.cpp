#include "perm.h"
using namespace std;
int ce;
int a[30020];
void init(int c,int t){
	ce=c;
	return;
}
vector<int> perm(int n){
	if(ce==9||ce==10){
		for(int i=0;i<n;i++){
			a[i]=0;
		}
		a[0]=0;
		int fir=1,res,k=1;
		for(int i=1;i<n;i++){
			res=query(0,i);
			if(res!=fir){
				a[i]=fir;
				for(int j=fir+1;j<res;j++){
					while(a[k]!=0){
						k++;
					}
					a[k]=j;
				}
			}
			fir=res;
		}
		vector<int>p;
		for(int i=0;i<n;i++){
			p.push_back(a[i]);
		}
		return p;
	}
	if(ce==11||ce==12){
		int l=0,r=n-1,mid;
		while(l<r){
			mid=(l+r)>>1;
			if(query(l,mid)>0){
				r=mid;
			}else{
				l=mid+1;
			}
		}
		a[l]=0;
		r=l;
		for(int i=1;i<n;i++){
			if(l==0){
				r++;
				a[r]=i;
				continue;
			}
			if(r==n-1){
				l--;
				a[l]=i;
				continue;
			}
			if(query(l-1,r)==i+1){
				l--;
				a[l]=i;
			}else{
				r++;
				a[r]=i;
			}
		}
		vector<int>p;
		for(int i=0;i<n;i++){
			p.push_back(a[i]);
		}
		return p;
	}
}
