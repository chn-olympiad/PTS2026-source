#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int cc;
void init(int c, int t) {
	cc=c;
}
vector<int> perm(int n){
	int zero=-1,lst;
	vector<int>ans(n);
	for(int i=0;i<n;i++){
		if(query(i,i)==1){
			zero=i;break;
			ans[i]=0;
		}
	}
	lst=1;
	int l,r,cnt=1;l=zero,r=zero;
	while(l>0||r<(n-1)){
		int ll,rr;ll=l;rr=r;
		bool flag=1;
		while(0<ll||rr<(n-1)){
			if(ll>0){
				ll--;	
				int tmp=query(ll,r);
				if(tmp!=lst){
					ans[ll]=cnt++;
					for(int i=ll+1;i<r;i++){
						if(tmp!=cnt&&ans[i]==0&&i!=zero){
							ans[i]=cnt++;
						}
					}
					lst=tmp;flag=0;
					l=ll;break;
					
				}
			}
			if(rr<(n-1)){
				rr++;
				int tmp=query(l,rr);
				if(tmp!=lst){
					ans[rr]=cnt++;
					for(int i=l+1;i<rr;i++){
						if(tmp!=cnt&&ans[i]==0&&i!=zero){
							ans[i]=cnt++;
						}
					}
					lst=tmp;flag=0;
					r=rr;break;
				}
			}
			
		}
		if(flag)break;
	} 
	for(int i=0;i<n;i++){
		if(ans[i]==0&&i!=zero){
			ans[i]=cnt++;
		}
	} 
	return ans;
}