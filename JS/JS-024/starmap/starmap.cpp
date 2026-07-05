#include "starmap.h"
int cc,tt,dot[5005],cta,ctb,vis[505];
std::set<int> edges[505];
void init(int c, int t) {
    cc=c,tt=t;
    return;
}
inline int doit(int p){
	int uu,vv;
	while(edges[p].size()>=2){
		uu=*(--edges[p].end());
		edges[p].erase(uu);
		edges[uu].erase(p);
		vv=*(--edges[p].end());
		edges[p].erase(vv);
		edges[vv].erase(p);
		dot[p]-=2;
		dot[uu]--,dot[vv]--;
		if(edges[uu].find(vv)!=edges[uu].end()){
			dot[uu]--,dot[vv]--;
			edges[uu].erase(vv),edges[vv].erase(uu);
		}else{
			dot[uu]++,dot[vv]++;
			edges[uu].insert(vv),edges[vv].insert(uu);
		}
//		std::cout<<p<<" "<<uu<<' '<<vv<<"&&\n";
		invert({std::vector<int>{p,uu,vv}});
	}
	if(edges[p].size()==0){
		vis[p]=1;
		return 0;
	}else{
		uu=*edges[p].begin();
		if(dot[uu]>=2) return uu;
		vis[uu]=vis[p]=1;
		return 0;
	}
	
}
int nps;
inline int check(){
	for(int i=1;i<=nps;i++){
		if(!vis[i]) return i;
	}
	return 0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
		nps=n;
	if(k==3){
		memset(dot,0,sizeof(dot));
		memset(vis,0,sizeof(vis));
		for(int i=1;i<=n;i++){
			edges[i].clear();
			for(int j=1;j<=n;j++){
				if(i==j) continue;
				edges[i].insert(j);
			}
		}
		cta=ctb=0;
		for(int i=0;i<m;i++){
			dot[u[i]]++,dot[v[i]]++;
			edges[u[i]].erase(v[i]);
			edges[v[i]].erase(u[i]);
		}
		int ans=n*(n-1)/2,cnt=0;
		if(k%2==1){
			for(int i=1;i<=n;i++) cnt+=(dot[i]%2==(n%2));
			ans-=cnt/2;
		}else{
			for(int i=1;i<=n;i++){
				if(dot[i]&1) cta++;
				else ctb++;
			}
			if(n%2==0){
				ans-=ctb%2;
			}else ans-=cta%2;
		}
		for(int i=1;i<=n;i++) dot[i]=n-1-dot[i];
	//	std::cout<<ans<<"\n";
		report(ans);
		cnt=check();
		while(cnt){
//			std::cout<<dot[cnt]<<" "<<vis[cnt]<<" "<<cnt<<" "<<edges[cnt].size()<<"**\n";
			cnt=doit(cnt);
			if(cnt==0) cnt=check();
		}
		return;
	}
	memset(dot,0,sizeof(dot));
	memset(vis,0,sizeof(vis));
	cta=ctb=0;
	for(int i=0;i<m;i++){
		dot[u[i]]++,dot[v[i]]++;
	}
	int ans=n*(n-1)/2,cnt=0;
	if(k%2==1){
		for(int i=1;i<=n;i++) cnt+=(dot[i]%2==(n%2));
		ans-=cnt/2;
		if(k*(k-1)/2%2==0){
			if(m%2!=ans%2){
				if(ans==n*(n-1)/2) ans-=3;
				else ans--;
			}
		}else{
			
		}
	}else{
		for(int i=1;i<=n;i++){
			if(dot[i]&1) cta++;
			else ctb++;
		}
		if(n%2==0){
			ans-=ctb%2;
		}else ans-=cta%2;
		if(k*(k-1)/2%2==0){
			if(m%2!=ans%2){
				ans--;
			}
		}else{
			
		}
	}
//	std::cout<<ans<<" "<<k<<" "<<n<<' '<<cta<<" "<<ctb<<" "<<cnt<<" "<<(n*(n-1))/2<<" "<<m<<"$\n";
	report(ans);
}
