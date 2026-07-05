//SN-1012 刘昱辰 西安市铁一中学
#include<bits/stdc++.h>
using namespace std;
const int MAXN=5000;
int n,c,t,u,v;
vector<int>e[MAXN+5];
map<int,double>p[MAXN+5];
int cc[MAXN+5][MAXN+5];
int tmp[MAXN+5],vis[MAXN+5];
void calc(int now,int id,int sum){
	if(id>=e[now].size()){
		for(int i=0;i<e[now].size();i++){
			if(cc[now][i]==1) continue;
			p[now][tmp[i]+1]+=p[e[now][i]][tmp[i]]*double(tmp[i])/double(sum);
		}
		return;
	}
	if(cc[now][id]==1){
		calc(now,id+1,sum);
		return;
	}
	for(pair<int,double> i:p[e[now][id]]){
		if(i.second==0) continue;
		tmp[id]=i.first;
		calc(now,id+1,sum+i.first);
	}
}
void dfs(int now){
	bool flag=true;
	for(int i=0;i<e[now].size();i++){
		int v=e[now][i];
		if(vis[v]){
			cc[now][i]=1;
			continue;
		}else cc[now][i]=0;
		vis[v]=1;
		flag=false;
		dfs(v);
	}
	if(flag) p[now][1]=1;
	else calc(now,0,0);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d",&n);
		memset(cc,0,sizeof(cc));
		for(int i=1;i<=n;i++){
			e[i].clear(),p[i].clear();
			vis[i]=0,tmp[i]=0;
		}
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		vis[1]=1;
		dfs(1);
		double ans=0,sum=0;
		for(pair<int,double> i:p[1]) sum+=i.second;
		for(pair<int,double> i:p[1]) ans+=((i.second/sum)*i.first);
		printf("%lld\n",(long long)(ans*998244353)%998244353);
	}
	return 0;
}

