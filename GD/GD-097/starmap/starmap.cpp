#include<bits/stdc++.h>
#include "starmap.h"

void init(int c, int t) {
    return;
}
bool mp[510][510],chose[510];
std::vector<std::vector<int> > opt;
int ans;
bool dfs(int n,int now,int all,int k,int p){
	int szopt=opt.size();
	if(szopt>=p) return false;
	if(all==k){
//		printf("选中了：\n");
//		for(int i=1;i<=n;i++){
//			if(chose[i]) printf("%d ",i);
//		}
		int cnt=0;
		for(int i=1;i<=n;i++){
			if(!chose[i]) continue;
			for(int j=i+1;j<=n;j++){
				if(!chose[j]) continue;
				if(!mp[i][j]) continue;
				if(!mp[j][i]) continue;
				cnt++;
			}
		}
//		printf("连了%d条边 ",cnt);
		if(k*(k-1)/2-cnt>cnt){
			std::vector<int> hello;
			hello.clear();
			for(int i=1;i<=n;i++){
				if(chose[i]) hello.push_back(i);
			}
			for(int i=1;i<=n;i++){
				if(!chose[i]) continue;
				for(int j=i+1;j<=n;j++){
					if(!chose[j]) continue;
					if(mp[i][j]) mp[i][j]=false;
					else mp[i][j]=true;
					if(mp[j][i]) mp[j][i]=false;
					else mp[j][i]=true;
				}
			}
			ans+=k*(k-1)/2-2*cnt;
			opt.push_back(hello);
//			printf("-> ok!\n");
			return true;
		}
//		printf("-> no!\n");
		return false;
	}
	if(now>n) return false;
	bool f=false;
	chose[now]=true;
	f|=dfs(n,now+1,all+1,k,p);
	chose[now]=false;
	f|=dfs(n,now+1,all,k,p);
	return f;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	ans=m;
	opt.clear();
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			mp[i][j]=mp[j][i]=false;
		}
	}
	int szu=u.size();
	for(int i=0;i<szu;i++){
		int st=u[i],ed=v[i];
		mp[st][ed]=mp[ed][st]=true;
	}
	while(dfs(n,1,0,k,p));
    report(ans);
    int szopt=opt.size();
    for(int i=0;i<szopt;i++){
//    	for(int j=0;j<k;j++) printf("%d ",opt[i][j]);
//    	printf("\n");
    	invert(opt[i]);
	}
}
