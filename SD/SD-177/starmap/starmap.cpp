#include "starmap.h"
#include<cstring>
#include<bitset>
#include<map>
#include<unordered_set>
std::map<int,std::map<int,int>> idx;
void init(int c, int t) {
    return;
}
std::unordered_set<std::bitset<28>> vis;//std::map<int,>
std::bitset<28> bs;
int ma,_n,_k;//cntl[501],cntr[501],
std::vector<std::vector<int>> op,ans;
void dfs(int rst,int now);
void dfs0(int id,int rst,int _rst,int _now,std::vector<int> &v){
	if(_n-id+1<rst)return;
	if(!rst){
		op.push_back(v);
		dfs(_rst,_now);
		op.pop_back();
		return;
	}
	for(auto &i:v){
		int u=i,v=id;
		if(u<v)std::swap(u,v);
		bs.flip(idx[u][v]);
		if(bs[idx[u][v]])_now++;
		else _now--;
	}
	v.push_back(id);
	dfs0(id+1,rst-1,_rst,_now,v);
	v.pop_back();
	for(auto &i:v){
		int u=i,v=id;
		if(u<v)std::swap(u,v);
		bs.flip(idx[u][v]);
		if(bs[idx[u][v]])_now++;
		else _now--;
	}
	dfs0(id+1,rst,_rst,_now,v);
}
void dfs(int rst,int now){
	if(vis.count(bs))return;
	vis.insert(bs);
	if(now>ma){
		ma=now;
		ans=op;
	}
	if(rst){
		std::vector<int> v;
		dfs0(1,_k,rst-1,now,v);
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    _n=n,_k=k;
    idx.clear();
    bs=0;
    int tot=0;
    for(int i=1;i<=n;i++){
    	for(int j=1;j<i;j++){
    		idx[i][j]=tot++;
		}
	}
	vis.clear();
//    std::memset(cntl,0,sizeof(cntl));
//    std::memset(cntr,0,sizeof(cntr));
    std::vector<std::vector<int>>().swap(op);
    std::vector<std::vector<int>>().swap(ans);
    ma=m;
    for(int i=0;i<m;i++){
    	if(u[i]<v[i]){
    		std::swap(u[i],v[i]);
    		bs[idx[u[i]][v[i]]]=1;
		}
	}
	dfs(p,m);
	report(ma);
	for(auto &i:ans){
		invert(i);
	}
}
