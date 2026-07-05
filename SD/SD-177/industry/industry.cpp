#include<iostream>
#include<vector>
#include<algorithm>
#include<array>
#include<queue>
#include<map>
using namespace std;
queue<int> q;
int c,n;
vector<int> edge[100001];
int dep[100001];
int len[100001];
int st[100001][18];
int f[100001];
int deg[100001];
int lg2[100001];
int rnk[100001];
int m,tot=1;
vector<int> son[100001];
vector<int> ceng[100001];
vector<int> qneed[100001];
array<int,5> query[100001];
long long res[100001];
bool vis[100001];
void dfs(int rt,int fa){
	dep[rt]=dep[fa]+1;
	st[rt][0]=fa;
	for(int i=1;i<18;i++){
		st[rt][i]=st[st[rt][i-1]][i-1];
	}
	for(auto i:edge[rt]){
		if(i==fa)continue;
		dfs(i,rt);
	}
}
int lca(int x,int y){
	if(dep[x]>dep[y])swap(x,y);
	int del=dep[y]-dep[x];
	while(del){
//		cout<<del<<'\n';
		int k=(del&(-del));
		del-=k;
		y=st[y][lg2[k]];
	}
	if(x==y)return y;
	for(int i=17;i>=0;i--){
		if(st[x][i]!=st[y][i]){
			x=st[x][i];
			y=st[y][i];
		}
	}
	return st[x][0];
}
void dfs2(int rt,int fa){
//	cout<<rt<<'\t'<<fa<<'\n';
	f[rt]=fa;
	deg[rt]=0;
	for(auto i:edge[rt]){
		if(i==fa)continue;
		deg[rt]++;
		vis[rt]=1;
//		cout<<"---"<<rt<<'\n';
		dfs2(i,rt); 
	}
	if(!vis[rt]){
//		cout<<"???"<<rt<<'\n';
		rnk[rt]=1;
		len[rt]=0;
		q.push(rt);
	}
}
bool cmp(int a,int b){
	return son[a]<son[b];
}
int ress[100001];
int to[100001];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	for(int i=2;i<=100000;i++){
		lg2[i]=lg2[i/2]+1;
	}
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	dfs(1,0);
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>query[i][0]>>query[i][1]>>query[i][2]>>query[i][3]>>query[i][4];
		if(!query[i][2]){
			qneed[query[i][0]].push_back(i);
		}
		else{
			int r=lca(query[i][0],query[i][1]);
			for(int j=query[i][0];j!=r;j=st[j][0]){
				qneed[j].push_back(i);
			}
			for(int j=query[i][1];j!=r;j=st[j][0]){
				qneed[j].push_back(i);
			}
			qneed[r].push_back(i);
		}
	}
	if(c==2){
		for(int i=1;i<=m;i++){
			if(query[i][2]){
				if(query[i][3]){
					int r=lca(query[i][0],query[i][1]);
					cout<<dep[query[i][0]]+dep[query[i][1]]-dep[r]*2+1<<'\n';
				}
				else{
					cout<<1<<'\n';
				}
			}
			else if(query[i][3]){
				cout<<1<<'\n';
			}
			else{
				cout<<int(query[i][0]==query[i][1])<<'\n';
			}
		}
	}
	deg[0]=-100000;
	for(int i=1;i<=n;i++){
		if(!qneed[i].empty()){
			dfs2(i,0);
			int lst=0;
			tot=1;
			while(!q.empty()){
//				cout<<deg[1]<<')';
				int id=q.front();vis[id]=0;deg[id]=0;
//				cout<<id<<";";
				q.pop();
				if(len[id]!=lst){
					++lst;
					for(auto j:ceng[lst]){
						stable_sort(son[j].begin(),son[j].end(),greater<>());
					}
					sort(ceng[lst].begin(),ceng[lst].end(),cmp);
					++tot;
//					cout<<ceng[lst][0]<<'='; 
					rnk[ceng[lst][0]]=tot;
//					cout<<ceng[lst][0]<<":"<<rnk[ceng[lst][0]]<<'\n';
					for(int j=1;j<ceng[lst].size();j++){
						if(son[ceng[lst][j]]==son[ceng[lst][j-1]])rnk[ceng[lst][j]]=tot;
						else rnk[ceng[lst][j]]=++tot;
//						cout<<ceng[lst][j]<<":"<<rnk[ceng[lst][j]]<<'\n';
					}
					for(auto j:ceng[lst]){
						vector<int>().swap(son[j]);
					}
					vector<int>().swap(ceng[lst]);
				}
//				cout<<"NXT";
				deg[f[id]]--;
//				cout<<f[id]<<'\t'<<deg[f[id]]<<'\n';
				for(int j=f[id];j=0;j=f[j])son[j].push_back(rnk[id]);
				if(!deg[f[id]]){
					len[f[id]]=lst+1;
//					cout<<lst+1<<"_____"<<f[id]<<'\n';
					ceng[lst+1].push_back(f[id]);
//					cout<<"||||"<<f[id];
					q.push(f[id]);
				}
			}
//			cout<<"----------\n";
//			cout<<i<<'\n';
			for(int j=1;j<=n;j++)rnk[j]=tot-rnk[j]+1,ress[j]=0;
			for(int j=1;j<=n;j++){
				ress[rnk[j]]++;
			}
			int cntn=0;
			for(int j=1;j<=n&&ress[j];j++){
				to[j]=cntn+1;
				cntn+=ress[j];
			}
			for(int j=1;j<=n;j++){
				rnk[j]=to[rnk[j]];
			}
//			for(int j=1;j<=n;j++){
//				cerr<<rnk[j]<<' ';
//			}
//			cerr<<'\n';
			for(auto j:qneed[i]){
				if(!query[j][3]){
					if(rnk[query[j][1]]<=query[j][4]){
					res[j]++;
//						cout<<j<<'\t'<<i<<'\t'<<query[j][1]<<'\t'<<rnk[query[j][1]]<<'\t'<<query[j][4]<<'\t'<<res[j]<<'\n';
					}
				}
				else{
					int r=lca(query[j][0],query[j][1]);
					for(int k=query[j][0];k!=r;k=st[k][0]){
						if(rnk[k]<=query[j][4]){
//							cout<<i<<'\t'<<k<<'\t'<<rnk[k]<<'\t'<<query[j][4]<<'\n';
							res[j]++;
						}
					}
					for(int k=query[j][1];k!=r;k=st[k][0]){
						if(rnk[k]<=query[j][4]){
//							cout<<i<<'\t'<<k<<'\t'<<rnk[k]<<'\t'<<query[j][4]<<'\n';
							res[j]++;
						}
					}
					if(rnk[r]<=query[j][4]){
//						cout<<i<<'\t'<<r<<'\t'<<rnk[r]<<'\t'<<query[j][4]<<'\n';
						res[j]++;
					}
				}
			}
		}
	}
//	cout<<res[284]<<'\n';
//	system("pause");
	for(int i=1;i<=m;i++){
		cout<<res[i]<<'\n';
	}
	return 0;
}
