#include "perm.h"

int osp,flag;
int a[30005],qs[15][15],pos[30005],b[30005];
bool vis[30005],vis2[20];
void init(int c, int t) {
   osp=c;
}
void check(int n){
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++) vis2[j]=0;
		int now=0;
		for(int j=i;j<n;j++){
			vis2[a[j]]=1;
			while(vis2[now]) now++;
			if(now!=qs[i][j]) return;
		}
	}
	flag=1;
}
void dfs(int x,int n){
	if(flag) return;
	if(x==n-1){
		check(n);
		return;
	}
	for(int i=0;i<n;i++){
		if(!vis[i]){
			a[x]=i;
			vis[i]=1;
			dfs(x+1,n);
			vis[i]=0;
			if(flag) return;
		}
	}
}
std::vector<int> perm(int n) {
	std::vector<int> res;
    if(osp<=3){
	   flag=0;
	   for(int i=0;i<n;i++) vis[i]=0;
	   for(int i=0;i<n;i++){
		   for(int j=i;j<n;j++) qs[i][j]=query(i,j);
	   }
	   a[0]=qs[1][n-1],a[n-1]=qs[0][n-2];
	   dfs(1,n);
	   for(int i=0;i<n;i++){
		   for(int j=i;j<n;j++) qs[i][j]=0;
	   }
	   
	   for(int i=0;i<n;i++) res.push_back(a[i]);
   }
   else{
	   int k=n-1;
	   for(int i=0;i<n;i++) pos[i]=0,vis[i]=0,a[i]=-1;
	   for(int i=1;i<n;i++){
		   b[i]=query(i,n-1);
		   if(!b[i]){
			   k=i-1;
			   break;
		   }
	   }
	   pos[0]=k;
	   a[k]=0;
	   vis[0]=1;
	   for(int i=n-2;i>k;i--) b[i]=query(0,i);
	   int now=100000;
	   for(int i=1;i<=k;i++){
		   if(b[i]<now){
			   now=b[i];
			   pos[b[i]]=i-1;
			   a[i-1]=b[i];
			   vis[b[i]]=1;
		   }
	   }
	   b[k]=query(0,k);
	   now=100000;
	   for(int i=n-2;i>=k;i--){
		   if(b[i]<now){
			   now=b[i];
			   pos[b[i]]=i+1;
			   a[i+1]=b[i];
			   vis[b[i]]=1;
		   }
	   }
	   now=0;
	   while(vis[now]&&now<n) now++;
	   for(int i=1;i<n&&now<n;i++){
		   if(vis[i]){
			   if(pos[i]<k&&a[pos[i]+1]==-1){
				   a[pos[i]+1]=now;
				   vis[now]=1;
				   pos[now]=pos[i]+1;
			   }
			   else if(pos[i]>k&&a[pos[i]-1]==-1){
				   a[pos[i]-1]=now;
				   vis[now]=1;
				   pos[now]=pos[i]-1;
			   }
			   while(vis[now]&&now<n) now++;
		   }
	   }
	   for(int i=0;i<n;i++) res.push_back(a[i]);
   }
   return res;
}
