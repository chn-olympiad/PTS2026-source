#include "perm.h"

void init(int c,int t){
	return;
}
std::vector<int> perm(int n) {
	int t[n+5],b[n+5];
	std::map<std::pair<int,int>,int>mp;
	mp.clear();
	std::vector<int>as;
	as.clear();
	for(int i=0;i<n;i++) t[i]=b[i]=0,as.push_back(-1);
	int l=0,r=n-1;
	while(l<=r){
	    int md=(l+r)>>1;
	    if((mp[{0,md}]=query(0,md))>0) r=md-1;
	    else l=md+1;
	}
	as[r+1]=0,l=r=r+1;
	for(int i=1;i<n;i++){
		if((l==1&&r==n)||(r-l+1>i&&(mp[{l,r}]?mp[{l,r}]:mp[{l,r}]=query(l,r))>i)){
			for(int j=l+1;j<=r-1;j++){
				if(as[j]==-1){
					as[j]=i;
					break;
				}
			}
		}else if((mp[{0,r}]?mp[{0,r}]:mp[{0,r}]=query(0,r))>i){
			int pl=0,pr=l-1,md;
			if(pl==pr){
				as[pr]=i,l=pr;
				continue;
			}
			while(pl<=pr){
			    md=(pl+pr)>>1;
			    if((mp[{md,r}]?mp[{md,r}]:mp[{md,r}]=query(md,r))>i) pl=md+1;
			    else pr=md-1;
			}
			as[pl-1]=i,l=pl-1;
		}else{
			int pl=r+1,pr=n-1,md;
			if(pl==pr){
				as[pr]=i,r=pr;
				continue;
			}
			while(pl<=pr){
			    md=(pl+pr)>>1;
			    if((mp[{l,md}]?mp[{l,md}]:mp[{l,md}]=query(l,md))>i) pr=md-1;
			    else pl=md+1;
			}
			as[pr+1]=i,r=pr+1;
		}
	}
    return as;
}
