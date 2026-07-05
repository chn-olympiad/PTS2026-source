#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
bool _a;
vector<int> s[100010];
int up[100010][25];
int dep[100010];
void dfs(int x,int fa){
	dep[x]=dep[fa]+1;
	for(int i=0;i<s[x].size();i++){
		int y=s[x][i];
		if(y==fa)	continue;
		up[y][0]=x;
		dfs(y,x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]){
		swap(x,y);
	}
	for(int i=17;i>=0;i--){
		if(dep[up[x][i]]>=dep[y]){
			x=up[x][i];
		}
	}
	if(x==y)	return x;
	for(int i=17;i>=0;i--){
		if(up[x][i]!=up[y][i]){
			x=up[x][i];
			y=up[y][i];
		}
	}
	return up[x][0];
}
bool _b;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int n,c;
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		s[x].push_back(y);
		s[y].push_back(x);
	}
	int cnt=0;
	for(int i=1;i<=n;i++){
		if(s[i].size()>2){
			cnt++;
		}
	}
	int m;
	cin>>m;
	if(c==1 || cnt==1){
		int k=0;
		for(int i=1;i<=n;i++){
			if(s[i].size()>2){
				k=i;
				break;
			}
		}
		while(m--){
			int x,y,ox,oy,r;
			cin>>x>>y>>ox>>oy>>r;
			if(x==y){
				cout<<1<<"\n";
				continue;
			}
			if(ox==0 && oy==0){
				if(x==k){
					cout<<(r>=2)<<"\n";
				}
				else if(y==k){
					cout<<(r>=2)<<"\n";
				}
				else{
					cout<<(r>=3)<<"\n";
				}
			}
			if(ox==0 && oy==1){
				if(x==k){
					cout<<1+(r>=2)<<"\n";
				}
				else if(y==k){
					cout<<1+(r>=2)<<"\n";
				}
				else{
					cout<<1+(r>=2)+(r>=3)<<"\n";
				}
			}
			if(ox==1 && oy==0){
				if(x==k){
					cout<<1+(r>=2)<<"\n";
				}
				else if(y==k){
					cout<<1+(r>=2)<<"\n";
				}
				else{
					cout<<1+(r>=2)+(r>=3)<<"\n";
				}
			}
			if(ox==1 && oy==1){
				if(x==k){
					cout<<(r>=2)+(r>=2)+2<<"\n";
				}
				else if(y==k){
					cout<<(r>=2)+(r>=2)+2<<"\n";
				}
				else{
					cout<<(r>=2)+(r>=2)+1+((r>=3)+(r>=2)+1)*2<<"\n";
				}
			}
		}
		return 0;
	}
	dfs(1,0);
	for(int j=1;j<=17;j++){
		for(int i=1;i<=n;i++){
			up[i][j]=up[up[i][j-1]][j-1];
		}
	}
//	if(c==2){
		while(m--){
			int x,y,ox,oy,r;
			cin>>x>>y>>ox>>oy>>r;
			if(x==y){
				cout<<"1\n";
				continue;
			}
			if(r==1){
				if(ox==1 && oy==1){
					cout<<dep[x]+dep[y]-dep[lca(x,y)]*2+1<<"\n";
				}
				else if(ox==0 && oy==0){
					cout<<"0\n";
				}
				else{
					cout<<"1\n";
				}
				continue;
			}
		}
//	}
	
	return 0;
}
