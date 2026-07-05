#include<bits/stdc++.h>
using namespace std;
int n,c,m,u,v,s,t,o1,o2,r,head[100009],cnt,cnc[100009],mm,dep[100009],upp[100009][29];
struct murasame{
	int t;
	int nxt;
}bian[200009];
void build(int x,int y){
	bian[++cnt].nxt=head[x];
	bian[cnt].t=y;
	head[x]=cnt;
}
void dfs(int cur){
	for(int i=head[cur];i;i=bian[i].nxt){
		int to=bian[i].t;
		if(!dep[to]){
			dep[to]=dep[cur]+1;
			upp[to][0]=cur;
			for(int i=1;i<=19;++i){
				upp[to][i]=upp[upp[to][i-1]][i-1];
			}
			dfs(to);
		}
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19;i>=0;--i){
		if(dep[upp[x][i]]>=dep[y])x=upp[x][i];
	}
	if(x==y)return x;
	for(int i=19;i>=0;--i){
		if(upp[x][i]!=upp[y][i])x=upp[x][i],y=upp[y][i];
	}
	return upp[x][0];
}
int getdis(int x,int y){
	return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;++i){
		cin>>u>>v;
		cnc[u]++;
		cnc[v]++;
		build(u,v);
		build(v,u);
	}
	dep[1]=1;
	dfs(1);
	cin>>m;
	if(c==1){
		for(int i=1;i<=n;++i){
			if(cnc[i]==n-1){
				mm=i;
				break;
			}
		}
	}
	while(m--){
		cin>>s>>t>>o1>>o2>>r;
		if(c==1){
			if(r==1){
				if(s!=t&&!o1&&!o2)cout<<"0\n";
				else if(s!=t&&o1&&!o2)cout<<"1\n";
				else if(s!=t&&!o1&&o2)cout<<"1\n";
				else if(s!=t){
					if(s==mm||t==mm){
						cout<<"2\n";
					}
					else cout<<"3\n";
				}
			}
			else if(r==2){
				if(s==mm||t==mm){
					if(o1^o2)cout<<"2\n";
					else if(o1&&o2)cout<<"4\n";
					else cout<<"1\n";
				}
				else {
					if(!o1&&!o2)cout<<"0\n";
					else if(o1^o2)cout<<"2\n";
					else cout<<"7\n";
				}
			}
			else {
				if(s==mm||t==mm){
					if(o1^o2)cout<<"2\n";
					else if(o1&&o2)cout<<"4\n";
					else cout<<"1\n";
				}
				else {
					if(!o1&&!o2)cout<<"1\n";
					else if(o1^o2)cout<<"3\n";
					else cout<<"9\n";
				}
			}
		}
		if(c==2){
			if(!o1&&!o2){
				if(s==t)cout<<"1\n";
				else cout<<"0\n;";
			}
			else if(o1^o2)cout<<"1\n";
			else {
				cout<<getdis(s,t)<<"\n";
			}
		}
		else cout<<"0\n";
	}
	return 0;
}
