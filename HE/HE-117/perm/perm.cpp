#include<bits/stdc++.h>
#include "perm.h"
void init(int c,int t){
	return;
}
std::vector<int> perm(int n) {
	int l,r;
	std::vector<int>v;
	int vis[30050],ovo[30050];
	memset(vis,0,sizeof(vis));
	memset(ovo,-1,sizeof(ovo));
    for(int i=0;i<n;i++){
    	if(query(i,i)==1){
    		l=i,r=i;
    		ovo[i]=0;
    		vis[0]=1;
    		break;
		}  
	}
	int cnt=1,po,st;
	while(l>=0&&r<n){
		if(l>=1&&query(l-1,r)>=cnt+1){
			ovo[--l]=cnt;
			st=l;
			vis[cnt]=1;
			po=query(l,r);
			if(po>cnt+1){
				for(int i=cnt+1;i<po;i++){
					st++;
					if(ovo[st]==-1){
						ovo[st]=i;
						vis[i]=1;
					}else i--;
				}
			} 
			cnt=po; 
		}else if(r+1<n&&query(l,r+1)>=cnt+1){
			ovo[++r]=cnt;
			st=r;
			vis[cnt]=1;
			po=query(l,r);
			if(po>cnt+1){
				for(int i=cnt+1;i<po;i++){
					st--;
					if(ovo[st]==-1){
						ovo[st]=i;
						vis[i]=1;
					}else i--;
				}
			}
			cnt=po;
		}else{
			if(l>0) l--;
			else r++;
		}
	}
	for(int i=0;i<n;i++){
		if(ovo[i]==-1){
			for(int j=0;j<n;j++){
				if(vis[j]==0){
					ovo[i]=j;
					vis[j]=1;
				}
			}
		} 
	}
	for(int i=0;i<n;i++){
		v.push_back(ovo[i]);
	}
    return std::vector<int>{v};
}
int main(){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	return 0;
}
