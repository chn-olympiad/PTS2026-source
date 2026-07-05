#include "perm.h"
using namespace std;
const int N=3e4+10;
int ans[N],p[N],top,pos[N];
bool vis[N];
void init(int c,int t){
}
std::vector<int> perm(int n){
	for(int i=0;i<=n;i++) ans[i]=-1,vis[i]=0,pos[i]=0;
	top=0;
	int las=-1,now=0;
	for(int i=1;i<n;i++){
		int num=query(i,n-1);
		if(num!=las) ans[i-1]=num,las=num;
		if(num==0){
			now=i-1;break;
		}
	}
	las=-1;
	for(int i=n-2;i>=now;i--){
		int num=query(0,i);
		if(num!=las) ans[i+1]=num,las=num;
	}
	top=0;
	for(int i=0;i<n;i++) if(ans[i]!=-1) vis[ans[i]]=1,pos[ans[i]]=i;
	for(int i=n-1;i>=0;i--) if(!vis[i]) p[++top]=i;
	int l,r;l=r=now;
	for(int num=1;num<n;num++){
		if(vis[num]){
			if(pos[num]<l){
				for(int i=pos[num]+1;i<l;i++) ans[i]=p[top--];
				l=pos[num];
			}
			else if(pos[num]>r){
				for(int i=r+1;i<pos[num];i++) ans[i]=p[top--];
				r=pos[num];
			}
		}
	}
	std::vector<int> da;
	for(int i=0;i<n;i++) da.push_back(ans[i]);
	return da;
}

