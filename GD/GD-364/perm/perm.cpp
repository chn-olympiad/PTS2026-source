#include<bits/stdc++.h>
#include "perm.h"
void init(int c,int t){
	return;
}
std::vector<int> perm(int n) {
	std::vector<int>p(n);
	for(int i=0;i<n;i++)p[i]=-1;
	int l=0,r=0;
	bool fl[201010]={};
    for(int i=1;i<=n;i++){
    	int aa=query(i-1,i-1);
    	if(aa!=0){
    		l=i,r=i;
    		break;
		}
	}
    int k=1;
    p[l-1]=0;
    fl[0]=1;
    while(r-l+1<n){
    	if(query(l-1,n-1)>k){
	    	for(int i=r+1;i<=n;i++){
	    		int aa=query(l-1,i-1);
	    		//std::cout<<aa<<" "<<k<<" "<<l<<" "<<i<<"\n";
	    		if(aa!=k){
	    			p[i-1]=k;
	    			fl[k]=1;
	    			if(aa>k+1){
	    				int tot=k+1;
	    				for(int j=l;j<i;j++){
	    					if(tot==aa)break;
	    					if(p[j-1]>-1)continue;
	    					p[j-1]=tot;
	    					fl[tot]=1;
	    					tot++;
						}
					}
					r=i;
					k=aa;
					break;
				}
			}	
		}
		else{
			for(int i=l-1;i>=1;i--){
				int aa=query(i-1,r-1);
				//std::cout<<aa<<" "<<k<<" "<<i<<" "<<r<<"\n";
				if(aa!=k){
					p[i-1]=k;
					fl[k]=1;
					if(aa>k+1){
						int tot=k+1;
						for(int j=i+1;j<=r;j++){
							if(tot==aa)break;
							if(p[j-1]>-1)continue;
							p[j-1]=tot;
							fl[tot]=1;
							tot++;
						}
					}
					l=i;
					k=aa;
					break;
				}
			}
		} 
	}
	int ls=0;
	for(int i=1;i<=n;i++){
		if(p[i-1]==-1){
			while(fl[ls])ls++;
			p[i-1]=ls;
			fl[ls]=1;
			//std::cout<<i<<" "<<p[i-1]<<"\n";
		}
	}
	return p;
}
