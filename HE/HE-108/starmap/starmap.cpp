#include<bits/stdc++.h>
#include "starmap.h"
void init(int c, int t) {
    return;
}
void report(int c);
void invert(std::vector<int> s);
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	int ans=0;
	vetor<int>vc[505];
	if(m==0&&n%2)report((n-1)*n/2);
	else{
		for(int i=1;i<=m;i++){
		    int u_=u[i],v_=v[i];
		    vc[u_].push_back(v_);
		    vc[v_].push_back(u_); 
			}
			int tot=0;
		for(int i=1;i<=n;i++)
			for(auto v_:vc[i])
				for(auto k_vc[v_])
					if(k==i)tot++;
		int cf=m-tot;
		report((n-1)*n/2-cf);
	}
}
//wo xiang chu te shu xing zhi le
//dan bu zhi dao wei shen me cheng xu yi zhi CE
//wo gai zen me ban
//wo lian bao li fen dou na bu dao 
//ru guo zhe ti bu shi jiao hu
