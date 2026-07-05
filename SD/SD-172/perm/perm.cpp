#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t){

	return;
}
std::vector<int> perm(int n){
	std::vector<int> ans;
	for(int i=0;i<n;i++){
		ans.push_back(-1);
	}
		for(int i=0;i<n;i++){
			if(query(i,i)==1){
				ans[i]=0;
				int lst=1;
				for(int l=i,r=i;l>0||r<n-1;){
					if(lst==n)break;// ?
					//cout<<l<<r<<" ";
					
					//cout<<l<<"-"<<r<<"\n";
					int el=r+1,er=n-1,mid,j=-1;
					while(el<=er){
						//cout<<el<<er<<" ";
						mid=(el+er)/2;
						int qq=query(l,mid);
						if(qq==lst)el=mid+1;
						else{
							er=mid-1;
							j=mid;
						}
					}
					//cout<<j<<"j";
					if(j!=-1){
						int qq=query(l,j);
						ans[j]=lst;
						//cout<<j<<lst<<"lst";
						int mn=lst+1,mx=qq-1;
						for(int kk=l;kk<=j;kk++){
							if(ans[kk]==-1){
								if(mn>mx)break;
								ans[kk]=mn;
								//cout<<mn<<mx<<"i?";
								mn++;	
							}
						}
						lst=qq;
						r=j;
					}
					
					//cout<<l<<"-"<<r<<"\n";
					el=0,er=l-1,mid,j=-1;
					while(el<=er){
						mid=(el+er)/2;
						int qq=query(mid,r);
						if(qq==lst)er=mid-1;
						else{
							el=mid+1;
							j=mid;
						}
					}
					//cout<<j<<"j";
					if(j!=-1){
						int qq=query(j,r);
						ans[j]=lst;
							//cout<<j<<lst<<"lst";
						int mn=lst+1,mx=qq-1;
						for(int kk=j;kk<=r;kk++){
							if(ans[kk]==-1){
								if(mn>mx)break;
								ans[kk]=mn;
								mn++;
							}
						}
						lst=qq;
						l=j;
					}
				}
				
				for(int i=0;i<n;i++){
					if(ans[i]==-1){
						ans[i]=lst++;
					}
				}
				break;
			}
		}
//	for(int i=1;i<=n;i++){
//		cout<<ans[i-1]<<" ";
//	}
	return ans;
}
