#include<bits/stdc++.h>
#include "perm.h"
void init(int c, int t){
    return;
}
int a[30005];
std::vector<int> perm(int n){
	std::vector<int>vt;
	while(!vt.empty())vt.pop_back();
	for(int i=0;i<=n-1;i++)a[i]=-1;
    int l=0,r=n-1,mid,nl,nr;
    while(l<=r){
		int mid=l+r>>1;
		if(query(l,mid)>0){
			r=mid-1;
			nl=nr=mid;
		}
		else{
			l=mid+1;
		}
	}
	a[nl]=0;
    for(int i=1;i<=n-1;i++){
		//std::cout<<i<<" "<<nl<<" "<<nr<<"\n";
		if(query(nl,nr)>i){
		//	if(vt.empty()){
				//std::cout<<i<<"ERR";
			//	exit(0);
		//	}
			a[vt[vt.size()-1]]=i;
			vt.pop_back();
			//std::cout<<"\n";
			continue;
		}
		int ans=-1;
	//	std::cout<<"IN\n";
		if(query(0,nr)>i){
			l=0,r=nl-1;
			//std::cout<<mid<<" "<<nr<<"\n";
			while(l<=r){
				mid=l+r>>1;
				
				if(query(mid,nr)>i){
					ans=mid;
					l=mid+1;
				}
				else{
					r=mid-1;
				}
			}
		}
		else{
			l=nr+1,r=n-1;
			while(l<=r){
				mid=l+r>>1;
				//std::cout<<nl<<"|"<<mid<<"\n";
				if(query(nl,mid)>i){
					
					ans=mid;
					r=mid-1;
				}
				else{
					l=mid+1;
				}
			}
		}
		if(ans<nl){
			for(int j=ans+1;j<nl;j++){
				if(a[j]==-1)vt.push_back(j);
			}
			a[ans]=i;
			nl=ans;
		}
		else{
			for(int j=nr+1;j<ans;j++){
				if(a[j]==-1)vt.push_back(j);
			}
			a[ans]=i;
			nr=ans;
		}
		//std::cout<<"\n";
	}
	while(!vt.empty())vt.pop_back();
	for(int i=0;i<=n-1;i++){
		vt.push_back(a[i]);
	}
	return vt;
}
