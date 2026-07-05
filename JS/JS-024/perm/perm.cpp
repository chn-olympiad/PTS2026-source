#include "perm.h"
int cc,tt,a[30005],m,vis[30004],tab[30004],emp=0;
std::vector<int> ans;
void init(int c, int t) {
    cc=c,tt=t;
    return;
}
inline int finds(){
	while(vis[emp]!=0) emp++;
	vis[emp]=-1;
	return emp;
}
std::vector<int> perm(int n) {
	m=0,ans.clear();
	for(int i=1;i<=n;i++) ans.push_back(0);
	int flg=0;
	memset(vis,0,sizeof(vis));
	m=0;
	for(int i=1;i<=n;i++){
		if(!flg){
			if(i==1){
				a[i]=n;
			}else{
				a[i]=query(i-1,n-1);
			}
			if(a[i]==0){
				m=i-1;
				flg=1;
				if(i==n) a[i]=n;
				else a[i]=query(0,i-1);
			}
		}else{
			if(i==n) a[i]=n;
			else a[i]=query(0,i-1);
		}
	}
	if(m==0) m=n;
	vis[0]=m,ans[m-1]=0;
	for(int i=m-1;i>=1;i--){
		if(a[i]!=a[i+1]){
			vis[a[i+1]]=i,ans[i-1]=a[i+1];
//		std::cout<<i<<' '<<a[i+1]<<"*\n";
		}
	}
//	std::cout<<ops<<")))\n";
	if(m==n){
		
	}else{
		a[m]=query(0,m-1);
		for(int i=m+1;i<=n;i++){
			if(a[i]!=a[i-1]){
				vis[a[i-1]]=i,ans[i-1]=a[i-1];
//				std::cout<<i<<" "<<a[i-1]<<"(((\n";			
				}
		}
	}
	int l=m,r=m;
	emp=0;
//	std::cout<<vis[2]<<"****&&%\n";
	for(int i=1;i<n;i++){
		if(vis[i]>0){
//			std::cout<<i<<" "<<vis[i]<<" "<<l<<" "<<r<<std::endl;
			if(l>vis[i]){
				for(int j=l-1;j>vis[i];j--){
					ans[j-1]=finds();
				}
				l=vis[i];
			}else{
				for(int j=r+1;j<vis[i];j++){
//					std::cout<<j<<std::endl;
					ans[j-1]=finds();
				}
				r=vis[i];
			}
//			std::cout<<"@@\n";
		}
	}
//	for(int i=0;i<n;i++) std::cout<<ans[i]<<" ";
//	std::cout<<"\n";
    return ans;
}
