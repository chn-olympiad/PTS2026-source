#include "perm.h"

void init(int c, int t){
    return;
}
std::vector<int> perm(int n) {
	int p[30010];
	int vis[30010],a[30010];
	for(int i=0;i<n;i++){
		p[i]=-1;
		vis[i]=0;
	}
	int wz=0;
    for(int i=0;i<n;i++){
    	int x=query(i,i);
    	if(x==1){
    		vis[0]=1;
    		p[i]=0;
    		wz=i;
    		break;
		}
	}
	int l=wz,r=wz;
	int w=1;
	while(w!=n){
		int f=0;
		for(int i=l-1;i>=0;i--){
			int x=query(i,r);
			if(x!=w){
				vis[w]=1;
				p[i]=w;
				w=x;
				l=i;
				f=1;
				break;
			}
		}
		if(f){
			continue;
		}
		for(int i=r+1;i<n;i++){
			int x=query(l,i);
			if(x!=1){
				vis[1]=1;
				p[i]=1;
				r=i;
				w=x;
				break;
			}
		}	
	}
	int cnt=0;
	for(int i=0;i<n;i++){
		if(!vis[i]) a[++cnt]=i; 
	}
	cnt=1;
	std::vector<int> q;
	for(int i=0;i<n;i++){
		if(p[i]==-1){
			p[i]=a[cnt++];
		}
		q.push_back(p[i]);
	}
    return q;
}
