#include <bits/stdc++.h>
#define int long long 
using namespace std;
int c,n,u,v,m;
vector<int> e[100005];
int ox,oy,s,t,r,kans=0,ans=0;
int dep[100005],f[100005][21];
void dfs(int x,int fa){
	f[x][0]=fa;
	for(int i=0;i<(int)e[x].size();i++){
		int y=e[x][i];
		if(y==fa){
			continue;
		}
		dep[y]=dep[x]+1;
		dfs(y,x);
	}
}
string st[15];
string px[15][15];
int cnt1[15];
bool cmp(string x,string y){
	return x>y;
}
int cnt=0;
void dfs1(int x,int fa){
	if(e[x].size()==1&&fa!=0){
		px[x][++cnt1[x]]="z";
		st[x]="z";
		return ;
	}
	for(int i=0;i<(int)e[x].size();i++){
		int y=e[x][i];
		if(y==fa){
			continue;
		}
		dfs1(y,x);
		for(int j=1;j<=cnt1[y];j++){
			px[x][++cnt1[x]]=px[y][j];
		}
	}
	sort(px[x]+1,px[x]+1+cnt1[x],cmp);
	string k="{";
	k+=px[x][1];
	for(int i=2;i<=cnt1[x];i++){
		k+=",";
		k+=px[x][i];
	}
	k+="}";
	st[x]=k;
	px[x][++cnt1[x]]=k;
}
int lca(int x,int y){
	if(dep[x]>dep[y]){
		swap(x,y);
	}
//	cerr<<x<<" "<<y<<" "<<dep[x]<<" "<<dep[y]<<'\n';
	for(int i=20;i>=0;i--){
		if(dep[x]<=dep[f[y][i]]){
			y=f[y][i];
		}
	}
//	cerr<<x<<" "<<y<<'\n';
	if(x==y){
		return x;
	}
	for(int i=20;i>=0;i--){
		if(f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<=n-1;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dep[1]=1;
	dfs(1,0);
//	for(int i=1;i<=n;i++){
//		cerr<<f[i][0]<<" ";
//	}
//	cout<<'\n';
	for(int j=1;j<=20;j++){
		for(int i=1;i<=n;i++){
			f[i][j]=f[f[i][j-1]][j-1];
//			cerr<<j<<" "<<f[i][j]<<'\n';
		}
	}
//	cerr<<lca(123,3244)<<'\n';
	cin>>m;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
	    if(ox==0&&oy==0&&n<=10){
	    	for(int i=1;i<=n;i++){
	    		st[i]="";
	    		cnt1[i]=0;
			}
	    	dfs1(s,0);
//	    	for(int i=1;i<=n;i++){
//	    		cout<<st[i]<<'\n';
//			}
//			cout<<ans<<'\n';
	    	int up=1;
	    	for(int i=1;i<=n;i++){
//	    		cout<<t<<" "<<st[t]<<" "<<st[i]<<" "<<(st[t]<st[i])<<'\n';
	    		if(st[t]<st[i]){
	    			up++;
				}
			}
//			cout<<up<<'\n';
			if(up<=r){
			    cout<<1<<'\n';
		    }
		    else{
		        cout<<0<<'\n';
			}
		}
		else if(r==1){
//			cerr<<"ehat:"<<ox<<"  "<<oy<<" "<<s<<" "<<t<<'\n';
			if(ox==0&&oy==0){
				if(s==t){
					cout<<1<<'\n';
				}
				else{
					cout<<0<<'\n';
				}
			}
			else{
				if(ox==1&&oy==1){
//					cerr<<s<<"  "<<t<<" "<<dep[s]<<" "<<dep[t]<<" "<<lca(s,t)<<"  "<<dep[lca(s,t)]<<'\n';					cout<<dep[s]+dep[t]-2*dep[lca(s,t)]<<'\n';
				    cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<'\n';
				}
				else{
					cout<<1<<'\n';
				}
			}
		}
		else{
			cout<<1<<'\n';
		}
	}
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
