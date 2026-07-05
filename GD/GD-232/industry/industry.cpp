#include<iostream>
#include<cstdio>
#include<queue>
#include<vector>
#include<algorithm>
using namespace std;
const int MAXN=1e6+5;
struct ee{
	vector<int>a;
	int x;
};
int n;
bool operator==(const vector<int>& x,const vector<int>& y){
	if(x.size()!=y.size())return false;
	for(int i=0;i<x.size();i++){
		if(x[i]!=y[i]){
			return false;
		}
	}
	return true;
}
bool operator<(const ee& x,const ee& y){
	for(int i=0;i<min(x.a.size(),y.a.size());i++){
		if(x.a[x.a.size()-i-1]!=y.a[y.a.size()-i-1]){
			return x.a[x.a.size()-i-1]<y.a[y.a.size()-i-1];
		}
	}
	if(x.a.size()!=y.a.size()){
		return x.a.size()>y.a.size();
	}
	return x.x<y.x;
}
priority_queue<ee>q;
vector<int>ed[MAXN];
vector<int>g[MAXN];
int dep[MAXN],du[MAXN];
int fat[MAXN];
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	fat[x]=fa;
	for(int i=0;i<ed[x].size();i++){
		if(ed[x][i]==fa)continue;
		g[ed[x][i]].push_back(x);du[x]++;
		dfs(ed[x][i],x);
	}
}
const int N=2006;
int ans[N][N];
vector<int>g2[MAXN];
bool cmp(int x,int y){
	return x>y;
}
void mak(int x){
	int l=n;
	for(int i=1;i<=n;i++){g[i].clear();g2[i].clear();}
	dfs(x,0);
	vector<int>emp;emp.clear();
	for(int i=1;i<=n;i++){
		if(!du[i]){
			q.push({emp,i});
		}
	}
	while(!q.empty()){
		ee t=q.top();q.pop();
		vector<int>tmp;tmp.push_back(t.x);
		while(!q.empty()&&q.top().a==t.a){
			tmp.push_back(q.top().x);q.pop();
		}
		l-=tmp.size();
		for(int i=0;i<tmp.size();i++){
			ans[x][tmp[i]]=l+1;
			for(int j=0,y;j<g[tmp[i]].size();j++){
				y=g[tmp[i]][j];
				du[y]--;
				g2[y].push_back(ans[x][tmp[i]]);
				if(g2[y].size()<g2[tmp[i]].size())g2[y].swap(g2[tmp[i]]);
				for(int k=0;k<g2[tmp[i]].size();k++)g2[y].push_back(g2[tmp[i]][k]);
				
				if(!du[y]){
					sort(g2[y].begin(),g2[y].end(),cmp);
					q.push({g2[y],y});
				}
			}
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1,x,y;i<n;i++){
		scanf("%d%d",&x,&y);
		ed[x].push_back(y);
		ed[y].push_back(x);
	}
	if(5<=c&&c<=8){
		for(int i=1;i<=n;i++)mak(i);
//		for(int i=1;i<=n;i++){
//			for(int j=1;j<=n;j++)printf("%d ",ans[i][j]);
//			printf("\n");
//		}
		int q;
		scanf("%d",&q);
		while(q--){
			int s,t,o1,o2,r;
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
//			printf("%d %d %d\n",s,t,ans[s][t]);
			printf("%d\n",ans[s][t]<=r);
		}
		return 0;
	}
	if(c==2){
		int q;
		scanf("%d",&q);
		dfs(1,0);
		while(q--){
			int s,t,o1,o2,r;
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
			int cnt=0;
			int x=s,y=t;
			if(dep[x]>dep[y]){
				swap(x,y);
			}
			while(dep[y]>dep[x]){
				y=fat[y];
				cnt++;
			}
			while(x!=y){
				x=fat[x];y=fat[y];
				cnt+=2;
			}cnt++;
			if(o1&&o2){
				printf("%d\n",cnt);
			}else{
				if(o1||o2){
					printf("1\n");
				}else{
					printf("%d\n",(s==t));
				}
			}
		}
		return 0;
	}
}
