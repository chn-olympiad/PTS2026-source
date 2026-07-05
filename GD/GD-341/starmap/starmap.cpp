#include "starmap.h"
void init(int c, int t) {
    return;
}
bool a[505][505];
int ans[505];
int lst[505];
int e[505][505];
int maxn=0;
void dfs(int x,int cnt,int k,int n){
	if(n-x+1<k-cnt)return;
	if(x>n){
		if(cnt!=k)return;
		int g=0;
		for(int i=1;i<=k;++i){
			for(int j=i+1;j<=k;++j){
				if(a[ans[i]][ans[j]])g--;
				else g++;
			}
		}
		if(g>maxn){
			maxn=g;
			for(int i=1;i<=k;++i)lst[i]=ans[i];
		}
		return;
	}
	dfs(x+1,cnt,k,n);
	ans[cnt+1]=x;
	dfs(x+1,cnt+1,k,n);
}
std::vector<int>s1;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;++i){
		for(int j=1;j<=n;++j)a[i][j]=0;
	}int num=0;
	for(int i=0;i<m;++i){
		a[u[i]][v[i]]=a[v[i]][u[i]]=1;
		num++;
	}

    maxn=0;
    int cn=0;
    
	
    while(1&&cn<p){	
    	maxn=0;
    	dfs(1,0,k,n);
    	if(maxn==0){
    		break;
    	}
    	s1.clear();
    	for(int i=1;i<=k;++i)ans[i]=lst[i];
    	for(int i=1;i<=k;++i){
    		for(int j=i+1;j<=k;++j){
    			if(a[ans[i]][ans[j]])a[ans[i]][ans[j]]=a[ans[j]][ans[i]]=0;
    			else a[ans[i]][ans[j]]=a[ans[j]][ans[i]]=1;
			}
			e[cn][i]=ans[i];
		}
		num+=maxn;
		++cn;
	}
	report(num);
	for(int i=0;i<cn;++i){
		
		s1.clear();
		for(int j=1;j<=k;++j)s1.push_back(e[i][j]);
		invert(s1);
	}
}
