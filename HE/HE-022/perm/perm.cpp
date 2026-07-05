#include"perm.h"
using namespace std; 
void init(int c,int t){
    return;
}
vector<int>perm(int n){
	vector<int>ans;
	int l=1,r=n,m,x,k=0,p[30001];
	for(int i=1;i<=n;i++){
		p[i]=-1;
	}
	while(l<=r){
		m=(l+r)/2;
		if(query(l,m)){
			r=m;
		}
		else{
			l=m+1;
		}
	}
	l=r;
	p[r]=0;
	while(1){
		if(l!=1){
			m=query(1,r);
			if(m!=k+1){
				l--;
				x=query(l,r);
				while(x!=m){
					if(x-1!=k){
						for(int i=l;i<=r;i++){
							if(p[i]==-1&&k<x-1){
								k++;
								p[i]=k;
							}
						}
					}
					l--;
					x=query(l,r);
				}
				for(int i=l;i<=r;i++){
					if(p[i]==-1&&k<m-1){
						k++;
						p[i]=k;
					}
				}
			}
		}
		if(l==1&&r==n){
			break;
		}
		if(r!=n){
			m=query(l,n);
			if(m!=k+1){
				r++;
				x=query(l,r);
				while(x!=m){
					if(x-1!=k){
						for(int i=r;i>=l;i--){
							if(p[i]==-1&&k<x-1){
								k++;
								p[i]=k;
							}
						}
					}
					r++;
					x=query(l,r);
				}
				for(int i=r;i>=l;i--){
					if(p[i]==-1&&k<m-1){
						k++;
						p[i]=k;
					}
				}
			}
		}
		if(l==1&&r==n){
			break;
		}
	}
	for(int i=1;i<=n;i++){
		ans.push_back(p[i]);
	}
    return ans;
}
