#include "perm.h"
const int N=30005;
int c,t;
void init(int c, int t) {
	c=c,t=t;
    return;
}
std::vector<int> perm(int n) {
    int nd[N],sdd;
    for(int i=0;i<n;i++) nd[i]=0;
    sdd=query(0,0);
    if(sdd==1){
    	int lst=1,num=0,js=2,sum,pos=1,sd;
    	nd[0]=0,nd[n-1]=query(0,n-2); 
    	for(int i=1;i<n-1;i++){
    		sdd=query(0,i);
    		if(sdd!=lst){
    			nd[i]=++num,num=sdd-1,js++,sum=lst+1,sd=sum;
    			while(sum<sdd){
    				if(nd[pos]==0){
    					nd[pos]=sum;
						sum++,js++;
					}
    				pos++;
				}
				lst=sdd;
			}
		} 
		for(int i=1;i<n;i++)if(nd[i]==0) nd[i]=js++; 
		for(int i=0;i<n;i++) printf("%d ",nd[i]);
	}
	else if(c>=11 && c<=12){
		bool vis[N];
		for(int i=0;i<n;i++) vis[i]=0;
		int pos=n-1,lst=n-1;
		sdd=query(0,pos-1);
		while(sdd>0){
			nd[pos]=sdd;
			vis[sdd]=1;
			pos--;
			sdd=query(0,pos-1);
		}
		nd[pos]=0;
		for(int i=0;i<pos;i++){
			while(vis[lst]==1 && lst>0)lst--;
			vis[lst]=1,nd[i]=lst;
		}
		for(int i=0;i<n;i++) printf("%d ",nd[i]);
	}
}