#include "perm.h"
const int N=3e4+10;
int ID,T,a[N],ans[105][105],cun[105],pos[105],rpos[105],vis[105],in[105][105],use[105],ok; 
void init(int c, int t) {
	ID=c,T=t;
    return;
}
int chk(int x,int y,int n){
	for (int i=0;i<n;i++) cun[i]=0;
	for (int i=x;i<=y;i++) cun[pos[i]]++;
	for (int i=0;i<=n;i++) if (!cun[i]) return i;
}
void dfs(int k,int n){
	if (k>=n){
		for (int i=0;i<n;i++)
			for (int j=i;j<n;j++) if (chk(i,j,n)!=ans[i][j]) return ;
		ok=1;
		return;
	}
	if (use[k]){
		dfs(k+1,n);
		return ;
	}
	for (int i=0;i<n;i++){
		if (!vis[i]&&!in[k][i]){
				pos[k]=i;
				vis[i]=1;
				dfs(k+1,n);
				vis[i]=0;
		}
		if (ok) return ;
	}
	return ;
}
void clean(int n){
	ok=0;
	for (int i=0;i<=n;i++) pos[i]=rpos[i]=vis[i]=use[i]=0;
	for (int i=0;i<=n;i++)
		for (int j=0;j<=n;j++) in[i][j]=ans[i][j]=0;
	return ;
}
std::vector<int> perm(int n) {
	clean(n);
	int id=0;
	std::vector<int> b;
	b.clear();
	if (ID>=11&&ID<=12){
		for (int i=0;i<n;i++) if (query(i,i)){
			id=i;
			break;
		}
		a[id]=0;
		int l=id-1,r=id+1,res=2;
		while (l>=0||r<n){
			if (query(l,r-1)==res&&l>=1){
				a[l]=res-1;
				res++,l--;
			}
			else{
				a[r]=res-1;
				res++,l--;
			}
		}
		for (int i=0;i<n;i++) b.push_back(a[i]);
		return b;
	}
	for (int i=0;i<n;i++)
		for (int j=i;j<n;j++)
			ans[i][j]=query(i,j);
	for (int i=0;i<n;i++)	
		for (int j=i;j<n;j++)
			if (i==j){
				if (ans[i][j]==1)
					pos[i]=0,rpos[0]=i,vis[0]=1,use[i]=1;
			}		
			else if (i+1<n&&ans[i][j]==ans[i+1][j]+1){
				pos[i]=ans[i+1][j],rpos[ans[i+1][j]]=i,vis[ans[i+1][j]]=1,use[i]=1;
			}
			else if (j-1>=0&&ans[i][j]==ans[i][j-1]+1){
				pos[j]=ans[i][j-1],rpos[ans[i][j-1]]=j,vis[ans[i][j-1]]=1,use[j]=1;
			}
	for (int i=0;i<n;i++)
		for (int j=i+1;j<n;j++)
			if (vis[i]&&vis[j]) 
				for (int p=i+1;p<=j-1;p++)	
					if (!vis[p]) for (int q=std::min(rpos[i],rpos[j]),maxn=std::max(rpos[i],rpos[j]);q<=maxn;q++)
									in[q][p]=1;
	dfs(0,n);
	for (int i=0;i<n;i++) b.push_back(pos[i]);
    return b;
}
/*
0 2
6
4 2 3 5 0 1
6
4 2 3 5 0 1

*/
