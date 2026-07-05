#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int deg[509],ans,cst;
void init(int c, int t) {
    return;
}
bool e[509][509];
int cnte,mxe;
vector<vector<int> >vn,vr;
vector<int>fs;
int lim,V,lV;
void srh(int x);
bool b[(1 << 19)];
void rev(int x,int y,int stp,int bin){
	if(y == lV){
		if(b[bin])
			return;
		b[bin] = true;
		vn.emplace_back(fs);
		fs.clear();
		srh(stp + 1);
		fs = vn[vn.size() - 1];
		vn.pop_back();
		b[bin] = false;
		return;
	}
	if(x > V)
		return;
	if(V - x + y >= lV)
		rev(x + 1,y,stp,bin);
	for(unsigned i = 0; i < fs.size(); i ++)
		cnte = cnte - (e[fs[i]][x]) + (!e[fs[i]][x]),e[fs[i]][x] ^= 1;
	fs.emplace_back(x);
	rev(x + 1,y + 1,stp,bin ^ (1 << x - 1));
	fs.pop_back();
	for(unsigned i = 0; i < fs.size(); i ++)
		cnte = cnte - (e[fs[i]][x]) + (!e[fs[i]][x]),e[fs[i]][x] ^= 1;
}
void srh(int x){
	if(cnte > mxe){
		mxe = cnte;
		//printf("%d\n",cnte);
		vr = vn;
		//for(unsigned i = 0; i < vr.size(); i ++){
    	//	for(unsigned j = 0; j < vr[i].size(); j ++)
    	//		printf(" %d ",vr[i][j]);
  	  	//	puts("");
  		//}
  		//puts("");
	}
	if(x > lim){
		return;
	}
	rev(1,0,x,0);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(unsigned i = 1; i <= n; i ++)
    	deg[i] = 0;
    for(unsigned i = 1; i <= n; i ++){
    	for(unsigned j = 1; j <= n; j ++){
    		e[i][j] = false;
		}
	}
	for(unsigned i = 0; i < m; i ++){
		e[u[i]][v[i]] = e[v[i]][u[i]] = true;
	}
	fs.clear();
	vn.clear();
	mxe = cnte = m;
	lim = p;
	vr.clear();
	vr.shrink_to_fit();
	V = n;
	lV = k;
    srh(1);
    report(mxe);
    //for(unsigned i = 0; i < vr.size(); i ++){
    //	for(unsigned j = 0; j < k; j ++)
    //		printf("%d ",vr[i][j]);
    //	puts("");
    //}
    for(unsigned i = 0; i < vr.size(); i ++){
    	invert(vr[i]);
    }
	return;
}
