#include "perm.h"
int vv[102][102],ans[102],num[102],l[102];
void init(int c,int t){return ;}
std::vector<int> perm(int n){
	std::vector<int> vint;
	int ccc=0,wh=0;
	for(int i=0;i<=n;i++)
	for(int j=0;j<=n;j++) vv[i][j]=0;
	for(int i=0;i<=n;i++) ans[i]=-1;
	for(int i=0;i<=n;i++) num[i]=0;
	for(int l=0;l<n;l++)
	for(int r=l;r<n;r++){
		int fz=query(l,r);
		for(int i=l;i<=r;i++)
		if(vv[fz][i]==0) vv[fz][i]=1;
	}
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++)
		if(vv[i][j]==0) num[i]++;
	}
	for(int i=0;i<n;i++)
		for(int j=0;j<n;j++){
			if(vv[i][j]==0&&ans[j]==-1) ans[j]=i;
			else if(vv[i][j]==0&&num[ans[j]]>=2){
				num[ans[j]]--;
				ans[j]=i;
			}else if(vv[i][j]==0) num[i]--;
		}
	for(int i=0;i<n;i++){
		bool flag=false;
		for(int j=0;j<n;j++){
			if(ans[j]==i){
				flag=true;
				break;
			}
		}
		if(!flag) l[++ccc]=i;
	}
	for(int i=1;i<=ccc;i++){
		for(int j=wh;j<n;j++){
			if(ans[j]==n-1){
				ans[j]=l[i];
				wh=j+1;
				break;
			}
		}
	}
	for(int i=0;i<n;i++) vint.push_back(ans[i]);
	return vint;
}
