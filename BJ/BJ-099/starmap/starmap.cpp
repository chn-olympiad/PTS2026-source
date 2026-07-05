#include"starmap.h"

int CASE;

void init(int c,int t){
	CASE=c;
	return;
}

int ppc(int x){
	int res=0;
	for(int i=0;i<=20;i++){
		if(x&(1<<i)){
			res++;
		}
	}
	return res;
}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	if(k==2){
		report(min(p,n*(n-1)/2-m));
		int e[510][510]={0};
		for(int i=0;i<m;i++){
			e[u[i]][v[i]]=1;
			e[v[i]][u[i]]=1;
		}
		for(int i=1;i<n;i++){
			for(int j=i+1;j<=n;j++){
				if(!e[i][j]){
					p--;
					vector<int> now;
					now.push_back(i);
					now.push_back(j);
					invert(now);
				}
				if(!p){
					break;
				}
			}
			if(!p){
				break;
			}
		}
		return;
	}
	if(1<=CASE&&CASE<=4){
		int maxc=-1;
		std::vector<std::vector<int>> mans;
		for(int i=0;i<=p;i++){
			int T=i;
			int ans[20][20]={0};
			for(int j=0;j<m;j++){
				ans[u[i]][v[i]]=1;
				ans[v[i]][u[i]]=1;
			}
			std::vector<std::vector<int>> nowans;
			while(T--){
				for(int j=0;j<(1<<n);j++){
					if(ppc(i)!=k){
						continue;
					}
					std::vector<int> now;
					for(int t=1;t<=n;t++){
						if(j&(1<<(t-1))){
							now.push_back(t);
						}
					}
					for(int x=0;x<now.size()-1;x++){
						for(int y=x+1;y<now.size();y++){
							ans[x][y]++;
							ans[y][x]++;
						}
					}
					nowans.push_back(now);
				}
			}
			int tot=0;
			for(int x=1;x<n;x++){
				for(int y=x+1;y<=n;y++){
					if(ans[x][y]&1){
						tot++;
					}
				}
			}
			if(tot>maxc){
				maxc=tot;
				mans=nowans;
			}
		}
		report(maxc);
		for(auto now:mans){
			invert(now);
		}
	}
}
