#include "perm.h"

int zt=0;

void init(int c,int t){
	zt=c;
	return;
}

std::vector<int> perm(int n) {
	if(zt==11||zt==12){
		int idx=1;
		int nw=0;
		std::vector<int> cs(n,0);
		while((nw=query(idx,n-1))!=0){
			cs[idx-1]=nw;
//			std::cout<<nw<<std::endl;
			idx++;
		}
		cs[idx-1]=0;
		idx--;
		for(int i=idx;i<n-1;i++){
			cs[i+1]=query(0,i);
		}
		return cs;
	}
    int nw=query(0,0);
    long long num[40017]={},ans[40017]={},vis[40017]={}; 
    for(int i=1;i<n;i++){
    	int xz=query(0,i);
    	if(xz!=nw){
    		ans[i]=nw;
    		num[nw]=1;
    		vis[i]=1;
		}
    	nw=xz;
	}
	nw=query(n-1,n-1);
	for(int i=n-2;i>=0;i--){
    	int xz=query(i,n-1);
    	if(xz!=nw){
    		ans[i]=nw;
    		num[nw]=1;
    		vis[i]=1;
		}
    	nw=xz;
	}
	std::vector<int> cs(n,0);
	int idx[2]={0,n/2},tot=0,fh[2]={1,-1},rd[40017],id=0;
	for(int i=0;i<n;i++){
		rd[i]=n-i-1;
	}
	std::random_shuffle(rd,rd+n);
	for(int i=0;i<n;i++){
		if(vis[i]==1){
			cs[i]=ans[i];
		}else{
			while(num[rd[id]]==1){
//				idx[0]+=fh[0];
				id++;
			}
			cs[i]=rd[id];
			num[rd[id]]=1;
//			tot++;
//			tot%=2;
		}
//		std::cout<<cs[i]<<" ";
	}
//	std::cout<<std::endl;
	return cs;
//	cs.clear();
//    return ;
}