#include "perm.h"
int f[110],a[110],vis[110];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n){
    if(n<=100){
    	for(int i=0;i<=n;i++)f[i]=0;
    	for(int len=1;len<=n;len++){
    		for(int i=0;i+len-1<n;i++){
    			int j=i+len-1;
    			if(j>=n)break;
    			int g=query(i,j);
    			for(int k=0;k<=n;k++){
    				vis[k]=0;
				}
    			for(int k=i;k<=j;k++){
    				if(f[k]){
    					vis[a[k]]=1;
					}    				
				} 
				int r=0;
				for(int k=i;k<=j;k++){
					if(f[k])continue;
					while(r<g&&vis[r])r++;
					if(r<g){
						f[k]=1;vis[r]=1;r++;
					}
					else{
						if(!a[k])a[k]=g+1;
						else if(a[k]==g)a[k]++;
					}
				}
			}
		}
		std::vector<int>ans;
		for(int i=0;i<n;i++){
			ans.push_back(a[i]);
		}
		return ans;
	}
    //{4, 2, 5, 3, 0, 1};
}
