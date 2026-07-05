#include<bits/stdc++.h>//MoCa T_T 
#include "starmap.h"
using namespace std;
void init(int c, int t) {
	srand(time(0));
    return;
}
int ans=0;
int e[510][510],cnt[510],n;
bool vis[510];
vector<vector<int> >ANS;
int clk=0;
inline bool find(int k){
	for(int i=1;i<=n;i++){//对每个点扩展 
		int u=i;
		vector<int>t;
		for(int j=1;j<=n;j++) vis[j]=0;
		t.push_back(i),vis[i]=1;
		for(int T=1;T<k;T++){//长度为 k 
			int v=0;
			for(int j=1;j<=n;j++) cnt[j]=0;
			for(int j=1;j<=n;j++){
				if(i==j || vis[j]) continue;
				for(int K=0;K<t.size();K++) if(!e[t[K]][j]) cnt[j]++;
			}
			int sum=0;
			for(int j=1;j<=n;j++) sum+=cnt[j];
			if(sum==0){
				for(int j=1;j<=n;j++) if(i!=j && !vis[j]){
					v=j;
					break;
				}
			}
			else{
				int T_T=rand()%sum+1;
				for(int j=1;j<=n;j++){
					if(i==j || vis[j]) continue;
					T_T-=cnt[j];
					if(T_T<=0){
						v=j;
						break;
					}
				}
			}
			t.push_back(v),vis[v]=1;
		}
		int CNT=0,PCNT=0;
		for(int i=0;i<t.size();i++) for(int j=i+1;j<t.size();j++){
			if(!e[t[i]][t[j]]) PCNT++;
			CNT++;
//			e[t[i]][t[j]]^=1,e[t[j]][t[i]]^=1;
		}
		if(2*PCNT-CNT<=0) continue;
		ANS.push_back(t);
		for(int i=0;i<t.size();i++) for(int j=i+1;j<t.size();j++)
			e[t[i]][t[j]]^=1,e[t[j]][t[i]]^=1;
		ans+=2*PCNT-CNT;
//		cout<<ans<<"\n";
//		for(int i=0;i<t.size();i++) cout<<t[i]<<" ";
//		cout<<"\n";
		return 1;
	}
	return 1;
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
	::n=n;
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) e[i][j]=0;
	for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	ans=m,ANS.clear();
	clk=clock();
	while(clock()-clk<550*1000) find(k);
	report(ans);
	for(int i=0;i<ANS.size();i++) invert(ANS[i]);
}