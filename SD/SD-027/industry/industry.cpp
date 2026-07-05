#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<queue>
#include<algorithm>
#define ll long long
using namespace std;
const int N=1e5+5;
int n,m;
vector<int> v[N];
int dep[N];
int sd[N],maxx1[N],maxx2[N];
int fa[N][25];
void dfs(int x,int f){
	dep[x]=dep[f]+1;
	maxx1[x]=maxx2[x]=0;
	for(int i=1;i<=20;i++){
		if(fa[x][i-1]) fa[x][i]=fa[fa[x][i-1]][i-1];
		else break;
	}
	for(int i=0;i<v[x].size();i++){
		int to=v[x][i];
		if(to==f) continue;
		fa[to][0]=x;
		dfs(to,x);
		if(sd[to]>maxx1[x]){
			maxx2[x]=maxx1[x];
			maxx1[x]=sd[to];
		}
		else maxx2[x]=max(maxx2[x],sd[to]);
	}
	sd[x]=maxx1[x]+1;
}
int LCA(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	int delta=dep[x]-dep[y];
	for(int i=0;i<=20;i++){
		if(delta&(1<<i)) x=fa[x][i];
	}
	if(x==y) return x;
	for(int i=20;i>=0;i--){
		if(fa[x][i]!=fa[y][i]){
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
int mlen[N];
void DP(int x,int f){
	for(int i=0;i<v[x].size();i++){
		int to=v[x][i];
		if(to==f) continue;
		if(sd[to]==maxx1[x]){
			mlen[to]=max(mlen[x]+1,maxx2[x]+1);
		}
		else mlen[to]=max(mlen[x]+1,maxx1[x]+1);
		DP(to,x);
	}
}
int solve1(int s,int t,int ox,int oy,int r){
	if(v[s].size()>1||v[t].size()>1){
		if(ox==0&&oy==0) return (r>=2);
		else if(ox==1&&oy==1) return (r>=2?4:2);
		else return (r>=2?2:1);
	}
	if(ox+oy==0) return (r>=3);
	if(ox+oy==1){
		return min(r,3);
	}
	else{
		if(r>=3) return 9;
		else if(r>=2) return 7;
		else return 3;
	}
}
ll solve2(int s,int t,int ox,int oy,int r){
	int dis=dep[s]+dep[t]-2*dep[LCA(s,t)]+1;
	if(ox+oy==0) return 0;
	else if(ox+oy==1) return 1;
	else return 1ll*dis;
}
int solve3(int x,int y,int ox,int oy,int r){
	if(x!=fa[y][0]&&y!=fa[x][0]) return 0;
	if(x==fa[y][0]){
		return (sd[y]==maxx1[x]&&sd[y]>=mlen[x]);
	}
	else{
		return (mlen[x]>=maxx1[x]);
	}
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int C,T;
	cin>>C;
	T=1;
	while(T--){
		cin>>n;
		int x,y;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		dfs(1,0);
		DP(1,0);
		cin>>m;
		int s,t,ox,oy,r;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t) cout<<1<<'\n';
			else if(n==2){
				if(ox==0&&oy==0) cout<<(r>=2);
				else if(ox==1&&oy==1) cout<<(r>=2?4:2);
				else cout<<(r>=2?2:1);
				cout<<'\n';
			}
			else if(C<=1){
				cout<<solve1(s,t,ox,oy,r)<<'\n';
			}
			else if(C<=2){
				cout<<solve2(s,t,ox,oy,r)<<'\n';
			}
			else if(C<=4){
				cout<<solve3(s,t,ox,oy,r)<<'\n';
			}
		}
	}
	return 0;
}
