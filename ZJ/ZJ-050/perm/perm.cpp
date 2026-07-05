#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n){
	std::vector<int> ans;
	int a[30044];
	for(int i=0;i<n;i++)a[i]=-1;
	int l1=0,r1=n-1,l,r;
	while(l1<r1){
		int mid=(l1+r1)>>1;
		int q=query(l1,mid);
		if(q==0){
			l1=mid+1;
			l=l1,r=l1;
		}
		else{
			r1=mid;
		}
	}
	a[l]=0;
	int sl=1;
	int wz1=l,wz2=l;
	while(sl<n){
		int q1=query(0,r);
		int r1;
		if(q1==sl){
			q1=query(l,n-1);
			int q;
			r1=r+1;
			while(1){
				q=query(l,r1);
				if(q!=sl){
					a[r1]=sl;
					sl++;r=r1;
					while(sl<q&&wz1<=r){
						if(a[wz1]==-1){
							a[wz1]=sl;
							sl++;
						}
						wz1++;
					}
					while(sl<q&&wz2>=l){
						if(a[wz2]==-1){
							a[wz2]=sl;
							sl++;
						}
						wz2--;
					}
				}
				if(sl==q1)break;
				r1++;
			}
		}
		else{
			int q;
			r1=l-1;
			while(1){
				q=query(r1,r);
				if(q!=sl){
					a[r1]=sl;
					sl++;l=r1;
					while(sl<q&&wz1<=r){
						if(a[wz1]==-1){
							a[wz1]=sl;
							sl++;
						}
						wz1++;
					}
					while(sl<q&&wz2>=l){
						if(a[wz2]==-1){
							a[wz2]=sl;
							sl++;
						}
						wz2--;
					}
				}
				if(sl==q1)break;
				r1--;
			}
		}
	}
	for(int i=0;i<n;i++){
		ans.push_back(a[i]);
	}
    return ans;
}
