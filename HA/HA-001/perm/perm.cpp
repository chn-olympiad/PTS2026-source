#include "perm.h"
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
	std::vector<int> v(n);
	for(int i=0;i<n;i++){
		v[i]=-1;
	}
	int l,r,cnt,cntt;
	for(int i=0;i<n;i++){
		if(query(i,i)){
			l=r=i;
			v[i]=0;
			break;
		}
	}
	bool flag;
	for(int i=1;i<n;i++){
		cntt=i;
		flag=false;
		for(int j=0;j<n;j++){
			if(j<=l){
				cnt=query(j,r);
				if(cnt==i&&cntt!=i){
					l=j-1;
					v[j-1]=i;
					flag=true;
					break;
				}
				cntt=cnt;
			}else if(j>=r){
				cnt=query(l,j);
				if(cnt!=i&&cntt==i){
					r=j;
					v[j]=i;
					flag=true;
					break;
				}
				cntt=cnt;
			}
		}
		if(!flag){
			for(int j=l;j<=r;j++){
				if(v[j]==-1){
					v[j]=i;
					break;
				}
			}
		}
	}
    return v;
}
