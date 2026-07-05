#include "starmap.h"

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int e[521][521],vis[521],ful=(k-1)*k/2,div=0,da=0;
    std::vector<std::vector<int>> inv;
    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j]=0;
    for(int i=0;i<m;i++){
    	e[std::min(u[i],v[i])][std::max(u[i],v[i])]=1;
	}
if(k==3){
	int ans=0,ap=0;
	std::vector<int> a1,a2;
	for(int p=1;p<=n;p++){
 	    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j]=0;
 	    for(int i=0;i<m;i++){
 		   	e[std::min(u[i],v[i])][std::max(u[i],v[i])]=1;
		}
		std::vector<int> v1,v2;int val=0;
		for(int i=1;i<=n;i++)if(i!=p){
			for(int j=1;j<i;j++)if(j!=p&&!e[j][i]){
				e[j][i]^=1;e[std::min(i,p)][std::max(i,p)]^=1;
				e[std::min(j,p)][std::max(j,p)]^=1;
				v1.push_back(i);v2.push_back(j);
			}
		}
		for(int i=1;i<=n;i++)if(i!=p){
			for(int j=1;j<i;j++)if(j!=p){
				if(!e[std::min(i,p)][std::max(i,p)]&&
				   !e[std::min(j,p)][std::max(j,p)]){
				e[j][i]^=1;e[std::min(i,p)][std::max(i,p)]^=1;
				e[std::min(j,p)][std::max(j,p)]^=1;
				v1.push_back(i);v2.push_back(j);
				   }
			}
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<i;j++)val+=e[j][i];
		}
		if(val>ans)ans=val,ap=p,a1=v1,a2=v2;
	}
	report(ans);
	for(int i=0;i<a1.size();i++)
		invert(std::vector<int>{a1[i],a2[i],ap});
	return;
}
else if(n<=18){
	int ans=0,ap=0,tag=0;
	std::vector<int> a1,a2;
	for(int p=0;p<(1<<n);p++){
		int pc=0;
		for(int i=0;i<n;i++){
			if((p>>i)&1)pc++;
		}
		if(pc!=k-2)continue;
 	    for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)e[i][j]=0;
 	    for(int i=0;i<m;i++){
 		   	e[std::min(u[i],v[i])][std::max(u[i],v[i])]=1;
		}
		std::vector<int> v1,v2;int val=0;
		for(int i=1;i<=n;i++)if(!((p>>(i-1))&1)){
			for(int j=1;j<i;j++)if(!((p>>(j-1))&1)&&!e[j][i]){
				e[j][i]^=1;
				for(int pp=p,pi=(pp&(-pp));pp;pp^=pi,pi=(pp&(-pp))){
					e[std::min(i,pi)][std::max(i,pi)]^=1;
					e[std::min(j,pi)][std::max(j,pi)]^=1;
				}
				v1.push_back(i);v2.push_back(j);tag^=1;
			}
		}
		for(int i=1;i<=n;i++)if(!((p>>(i-1))&1)){
			for(int j=1;j<i;j++)if(!((p>>(j-1))&1)){
				int ci=0,cj=0;
				for(int pp=p,pi=(pp&(-pp));pp;pp^=pi,pi=(pp&(-pp))){
					ci+=e[std::min(i,pi)][std::max(i,pi)];
					cj+=e[std::min(j,pi)][std::max(j,pi)];
				}
				if(k-2-ci>ci&&k-2-cj>cj){
					e[j][i]^=1;
					for(int pp=p,pi=(pp&(-pp));pp;pp^=pi,pi=(pp&(-pp))){
						e[std::min(i,pi)][std::max(i,pi)]^=1;
						e[std::min(j,pi)][std::max(j,pi)]^=1;
					}
					v1.push_back(i);v2.push_back(j);
				}
			}
		}
		if(tag){
			for(int i=1;i<=n;i++)if((p>>(i-1))&1){
				for(int j=1;j<i;j++)if((p>>(j-1))&1){
					e[j][i]^=1;
				}
			}
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<i;j++)val+=e[j][i];
		}
		if(val>ans)ans=val,ap=p,a1=v1,a2=v2;
	}
	report(ans);
	for(int i=0;i<a1.size();i++){
		std::vector<int> aa{a1[i],a2[i]};
		for(int i=0;i<n;i++)if((ap>>i)&1)aa.push_back(i+1);
		invert(aa);
	}
	return;
}
	/*int ans=m;
	for(int o=1;o<=p;o++){
		for(int i=1;i<=n;i++)vis[i]=0;
		for(int i=1;i<=n-k;i++){
			int mi=100000,mp=0;
			for(int u=1,ua=0;u<=n;u++,ua=0)if(!vis[u]){
				for(int v=1;v<=n;v++)if(v!=u&&!vis[v]){
					ua+=(e[std::min(u,v)][std::max(u,v)]==0);
				}
				if(ua<mi)mi=ua,mp=u;
			}
			vis[mp]=1;
		}
		int ad=0,rd=0;
		for(int u=1;u<=n;u++)if(!vis[u])
			for(int v=1;v<u;v++)if(!vis[v]){
				if(e[v][u])rd++;else ad++;
			}
		//if(ad<=rd)break;
		for(int u=1;u<=n;u++)if(!vis[u])
			for(int v=1;v<u;v++)if(!vis[v]){
				e[v][u]^=1;
			}
		ans+=ad-rd;
		if(ans>da)da=ans,div=o;
		inv.push_back(std::vector<int>());
		for(int i=1;i<=n;i++)if(!vis[i])
			inv[inv.size()-1].push_back(i);
	}
	report(da);//inv.size()
	for(int i=0;i<div;i++)invert(inv[i]);*/
	/*int aa[521];
	for(int s=0;s<(1<<n);s++){
		int pc=0;
		for(int i=0;i<n;i++){
			aa[i+1]=((s>>i)&1);
			if((s>>i)&1)pc++;
		}
		if(pc!=k-2)continue;
		for(int i=1;i<=n;i++)if(!aa[i]){
			for(int j=1;j<i;j++)if(!aa[j]&&!e[j][i]){
				for(int )
			}
		}
	}*/
}
