#include<bits/stdc++.h>
#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int> ans;
    for(int i=0;i<n;i++)ans.push_back(-1);
    int cnt=1,l=0,r=0;
    for(int i=0;i<n;i++){
    	int res=query(i,i);
    	if(res==cnt){
    		ans[i]=cnt-1;
    		l=i;r=i;cnt++;
    		break;
		}
	}
    while(cnt<=n){
    	int flag=0;
    	for(int i=l-1;i>=0;i--){
    		int res=query(i,r);
    		if(res>=cnt){
    			flag=1;
    			ans[i]=cnt-1;
    			if(res>cnt){
    				for(int j=i+1;j<r;j++){
    					if(ans[j]==-1){
    						ans[j]=cnt;
    						cnt++;
						}
						if(cnt==res)break;
					}
				}
				cnt++;
				l=i;
				break;
			}
		}
		if(flag)continue;
		for(int i=r+1;i<n;i++){
			int res=query(l,i);
			if(res>=cnt){
				ans[i]=cnt-1;
				if(res>cnt){
					for(int j=i-1;j>l;j--){
						if(ans[j]==-1){
							ans[j]=cnt;
							cnt++;
						}
						if(cnt==res)break;
					}
				}
				cnt++;
				r=i;
				break;
			}
		}
	}
    return ans;
}
