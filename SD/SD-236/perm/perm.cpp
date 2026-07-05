#include "perm.h" 

void init(int c,int t){
	return;
}

std::vector<int> ans;
bool vs[30005];
int nk;
int g[105][105];
bool fid;

void dfs(int x){
	if(x == nk){
		for(int l = 0;l < nk;++ l){
			std::vector<bool> v(nk);
			for(int r = l;r < nk;++ r){
				v[ans[r]] = 1;
				int mex = nk+1;
				for(int i = 0;i < nk;++ i)
					if(v[i] != 1){
						mex = i;
						break;
					}
				if(mex != g[l][r]) return;
			}
		}
		fid = 1;
		return;
	}
	for(int i = 0;i < nk;++ i){
		if(!vs[i]){
			ans.push_back(i);
			vs[i] = 1;
			dfs(x+1);
			if(fid) return;
			vs[i] = 0;
			ans.pop_back();
		}
	}
	return;
} 

std::vector<int> perm(int n){
	for(int i = 0;i < n;++ i) vs[i] = 0;
	nk = n;fid = 0;ans.clear();
	for(int i = 0;i < n;++ i)
		for(int j = i;j < n;++ j)
			g[i][j] = query(i,j);
	dfs(0);
	return ans;
}
//0pts(???15pts如果这样能过编的话 
