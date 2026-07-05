#include "starmap.h"
#include<vector>

int a[20][20];
int step[600][20];
int anstep[600][20];
int ansnum;
int pp,kk,nn,mm;
int cc,tt;
int ans=0;

void dfs(int dep,int ret);
void gen(int dep,int len,int last,int ret){
	if(len==kk+1){
		for(int i=1;i<kk;++i){
			for(int j=i+1;j<=kk;++j){
				if(a[step[dep][i]][step[dep][j]]==1){
					a[step[dep][i]][step[dep][j]]=0;
					--ret;
				}
				else{
					a[step[dep][i]][step[dep][j]]=1;
					++ret;
				} 
			}
		}
		dfs(dep+1,ret);
		for(int i=1;i<kk;++i){
			for(int j=i+1;j<=kk;++j){
				if(a[step[dep][i]][step[dep][j]]==1){
					a[step[dep][i]][step[dep][j]]=0;
				}
				else{
					a[step[dep][i]][step[dep][j]]=1;
				} 
			}
		}
		return ;
	}
	for(int i=last+1;i<nn;++i){
		step[dep][len]=i;
		gen(dep,len+1,i,ret);
	}
}
void dfs(int dep,int ret){
	if(ret>ans){
		ans=ret;
		ansnum=dep;
		for(int i=1;i<dep;++i){
			for(int j=1;j<=kk;++j){
				anstep[i][j]=step[i][j];
			}
		} 
	}
	if(dep==pp+1){
		return ;
	}
	gen(dep,1,0,ret);
}


void init(int c, int t) {
	cc=c;tt=t;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    nn=n;
    mm=m;
    kk=k;
    pp=p;
    int ret=0;
    for(int i=0;i<mm;++i){
    	int x=std::min(u[i],v[i]);
    	int y=std::max(u[i],v[i]);
    	a[x][y]=1;
    	++ret;
	}
	dfs(1,ret);
    report(ans);
    for(int i=1;i<ansnum;++i){
		std::vector<int> tmp;
    	for(int j=1;j<=kk;++j){
    		tmp.push_back(anstep[i][j]);
		}
		invert(tmp);
	}
	return ;
}
