#include "perm.h"
using namespace std;
const int N=1e5+5;
void init(int c, int t){
    return;
}
int ans[N];
int vis[N];
vector<int> perm(int n) {
	memset(ans,-1,sizeof(ans));
	memset(vis,-1,sizeof(vis));
	int k=query(1,n-1);
	ans[0]=k;
	vis[k]=0;
	k=query(0,n-2);
	ans[n-1]=k;
	vis[k]=n-1;
	bool flag=0;
	for(int i=1;vis[0]==-1;i++){
		k=query(0,i);
		if(k!=0){
			vis[0]=i;
			ans[i]=0;
			if(k>=2){
				flag=1;
			}
			break;
		}
	}
	if(vis[1]==-1&&!flag){
		for(int i=vis[0]+1;vis[1]==-1&&i<n;i++){
			k=query(vis[0],i);
			if(k>=2){
				vis[1]=i;
				ans[i]=1;
				break;
			}
		}
	}
	else if(vis[1]==-1&&flag){
		for(int i=vis[0]-1;vis[1]==-1&&i>0;i--){
			k=query(i,vis[0]);
			if(k>=2){
				vis[1]=i;
				ans[i]=1;
				break;
			}
		}
	}
	if(vis[0]>vis[1]){
		swap(vis[0],vis[1]);
	}
	int l=query(0,vis[1]);
	int r=query(vis[0],n-1);
	int mid=query(vis[0],vis[1]);
	int fmid=vis[0],lmid=0,rmid=vis[1];
	for(int i=2;i<mid;i++){
		ans[++fmid]=i;
		vis[i]=fmid;
	}
	for(int i=mid+1;i<l;i++){
		if(vis[i]!=-1){
			continue;
		}
		ans[++lmid]=i;
		vis[i]=lmid;
	}
	for(int i=mid+1;i<r;i++){
		if(vis[i]!=-1){
			continue;
		}
		ans[++rmid]=i;
		vis[i]=rmid;
	}
	int cnt=2;
	for(int i=lmid+1;i<vis[0];i++){
		while(vis[cnt]!=-1){
			cnt++;
		}
		ans[i]=cnt;
		vis[cnt]=i;
	}
	for(int i=fmid+1;i<vis[1];i++){
		while(vis[cnt]!=-1){
			cnt++;
		}
		ans[i]=cnt;
		vis[cnt]=i;
	}
	for(int i=rmid+1;i<n;i++){
		while(vis[cnt]!=-1){
			cnt++;
		}
		ans[i]=cnt;
		vis[cnt]=i;
	}
	vector<int> rans;
	for(int i=0;i<n;i++){
		rans.push_back(ans[i]);
	}
	return rans;
}
