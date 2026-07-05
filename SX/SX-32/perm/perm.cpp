#ifndef PERM_H
#define PERM_H
#include "perm.h"
#include <vector>
int n;
void init(int c, int t);
std::vector<int> perm(n);
int query(int l, int r);
int op[30020];
#endif // PERM_H

void init(int c, int t) {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
//	if(c==12||c==13){
		for(int i=1;i<=t;i++){
			for(int j=0;j<n;j++){
				op[j]=-1;
			}
			int l=0,r=n-1,mid;
			while(l<r){
				mid=(l+r)/2;
				int xx=query(l,mid);
				if(xx==0){
					l=mid+1;
				}
				else if(xx!=0){
					r=mid;
				}
			}
			op[mid]=0;
			l=mid-1;
			r=mid;
			int kl=1;
			while(kl<(n-1)){
				int xx=query(l,r);
				if(xx==kl&&op[l]==-1){
					op[l]=xx;
					kl++;
					l--;
				}
				else if(xx==kl&&op[r]==-1){
					op[r]=xx;
					kl++;
					r++;
				}
				else if(xx!=kl){
					if(op[l]==-1){
						r++;
						op[r]=xx;
						kl++;
					}
					else if(op[r]==-1){
						l++;
						op[l]=xx;
						kl++;
					}
				}
			}
			for(int i=0;i<n;i++){
				std::cout<<op[i]<<" ";
			}
		}
//	}
    return;
}
std::vector<int> perm(int n) {
	return n;
}
