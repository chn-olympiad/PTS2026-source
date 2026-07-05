#include<bits/stdc++.h>
using namespace std;
int c,n,m,lx,ly,root,dep[1000005],st[400005][20],pos[1000005],cnt;
vector<int>edges[1000005];
void dfs(int x,int f){
	st[++cnt][0]=x;
	pos[x]=cnt;
	for(auto y:edges[x]){
		if(y==f)continue;
		dep[y]=dep[x]+1;
		dfs(y,x);
		st[++cnt][0]=x;
	}
}
int __lca(int x,int y){
	x=pos[x];
	y=pos[y];
	if(x>y)swap(x,y);
	int k=__lg(y-x+1);
	if(dep[st[x][k]]<dep[st[y-(1<<k)+1][k]])return st[x][k];
	else return st[y-(1<<k)+1][k];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	if(c==2){
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			edges[x].push_back(y);
			edges[y].push_back(x); 
		}
		dfs(1,0);
		for(int j=1;j<19;j++){
			for(int i=1;i<=cnt;i++){
				if(dep[st[i][j-1]]<dep[st[i+(1<<j-1)][j-1]])st[i][j]=st[i][j-1];
				else st[i][j]=st[i+(1<<j-1)][j-1];
			}
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==1&&oy==1){
				int lca=__lca(t,s);
				cout<<dep[s]+dep[t]-2*dep[lca]+1<<'\n';
			}
			else if(ox==1||oy==1)cout<<1<<'\n';
			else if(s==t)cout<<1<<'\n';
			else cout<<0<<'\n';
		}
		return 0;
	}
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		if(x==lx||x==ly)root=x;
		else root=y;
		lx=x;
		ly=y;
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		r=min(r,3);
		if(s==t)ox=oy=0;
		if(ox){
			if(oy){
				if(r==1){
					if(s==root||t==root)cout<<2<<'\n';
					else cout<<3<<'\n';
				}
				else if(r==2){
					if(s==root||t==root)cout<<4<<'\n';
					else cout<<7<<'\n';
				}
				else{
					if(s==root||t==root)cout<<4<<'\n';
					else cout<<9<<'\n';
				}
			}
			else{
				if(r==1)cout<<1<<'\n';
				else if(r==2||(r==3&&(s==root||t==root)))cout<<2<<'\n';
				else cout<<3<<'\n';
			}
		}
		else{
			if(oy){
				if(r==1)cout<<1<<'\n';
				else if(r==2||(r==3&&(s==root||t==root)))cout<<2<<'\n';
				else cout<<3<<'\n';
			}
			else{
				if(r==1){
					if(s==t)cout<<1<<'\n';
					else cout<<0<<'\n';
				}
				else if(r==2){
					if(s==root||t==root||s==t)cout<<1<<'\n';
					else cout<<0<<'\n';
				}
				else cout<<1<<'\n';
			}
		}
	}
}
