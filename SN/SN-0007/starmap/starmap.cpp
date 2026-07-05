#include "starmap.h"
void init(int c, int t) {
    return;
}
int g[510][510],fl,h[510],num,v[510];
std::vector<int>ss[510*510];
void dfs(int x,int k,int n){
	if(fl)return;
	if(x==k+1){
		int ret=0;
		for(int i=1;i<=k;i++){
			for(int j=1;j<=k;j++){
				if(i==j)continue;
				if(g[h[i]][h[j]])ret++;
				else ret--;
			}
		}
		if(ret<0){
			fl=1;
			for(int i=1;i<=k;i++){
				for(int j=1;j<=k;j++){
					if(i==j)continue;
					g[h[i]][h[j]]^=1;
				}
			}
			num++;
			for(int i=1;i<=k;i++){
				ss[num].push_back(h[i]);
			}
		}
		return;
	}
	for(int i=1;i<=n;i++){
		if(v[i])continue;
		h[x]=i;
		v[i]=1;
		dfs(x+1,k,n);
		v[i]=0;
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	memset(g,0,sizeof(g));
	for(int i=0;i<m;i++){
		g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	}
    if(k==3){
	   	std::queue<int>q[510];
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				if(i!=j&&!g[i][j])q[i].push(j);
			}
		}
		int num=0,h1[250010],h2[250010],h3[250010];
		for(int z=1;z<=p;z++){
			for(int i=1;i<=n;i++){
				int xx=0,yy=0;
				while(q[i].size()){
					int x=q[i].front();
					q[i].pop();
					if(!g[i][x]){
						xx=x;
						g[i][x]=g[x][i]=1;
						break;
					}
				}
				while(q[i].size()){
					int x=q[i].front();
					q[i].pop();
					if(!g[i][x]){
						yy=x;
						g[i][x]=g[x][i]=1;
						break;
					}
				}
				if(xx&&yy){
					g[xx][yy]^=1,g[yy][xx]^=1;
					if(!g[xx][yy])q[xx].push(yy),q[yy].push(xx);
					num++;
					h1[num]=i,h2[num]=xx,h3[num]=yy;
					break;
				}
				else{
					g[i][xx]=g[xx][i]=0;
					q[i].push(xx);
				} 
			}
		}
		int ret=0;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				if(g[i][j]){
					ret++;
				}
			}
		}
		ret/=2;
		report(ret);
		for(int i=1;i<=num;i++){
			std::vector<int>s;
			s.push_back(h1[i]);
			s.push_back(h2[i]);
			s.push_back(h3[i]);
			invert(s);
		}
	}
	else{
		num=0;
		for(int z=1;z<=p;z++){
			fl=0;
			dfs(1,k,n);
			if(!fl)break;
		}
		int ret=0;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				if(g[i][j]){
					ret++;
				}
			}
		}
		ret/=2;
		report(ret);
		for(int i=1;i<=num;i++){
			invert(ss[i]);
			ss[i].clear();
		}
	}
}
