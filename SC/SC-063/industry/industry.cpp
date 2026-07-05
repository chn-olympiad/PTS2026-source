#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,q;
int qs[N],qt[N],qox[N],qoy[N],qr[N];
int ans[N];
vector<int>a[N];
int f[N][20],dep[N];
void dfs(int x,int fa){
	f[x][0]=fa,dep[x]=dep[fa]+1;
	for(int i=1;f[f[x][i-1]][i-1];i++){
		f[x][i]=f[f[x][i-1]][i-1];
	}
	for(int i=0;i<a[x].size();i++){
		int y=a[x][i];
		if(y==fa)continue;
		dfs(y,x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=18;i>=0;i--){
		if(dep[f[x][i]]>=dep[y]){
			x=f[x][i];
		}
	}
	if(x==y)return x;
	for(int i=18;i>=0;i--){
		if(f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
int X;
bool A(){
	for(int i=1;i<=n;i++){
		if(a[i].size()==n-1){
			X=i;
			return true;
		}
	}
	return false;
}
int s,t,ox,oy,r;
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		a[x].push_back(y);
		a[y].push_back(x);
	}
	dfs(1,0);
	cin>>q;
	for(int i=1;i<=q;i++){
		cin>>qs[i]>>qt[i]>>qox[i]>>qoy[i]>>qr[i];
	}
	if(A()){
		for(int i=1;i<=q;i++){
			s=qs[i],t=qt[i],r=qr[i];
			ox=qox[i],oy=qoy[i];
			if(s==t){
				ans[i]=(r>0?1:0);
				continue;
			}
			if(s!=X&&t!=X){
				if(!ox&&!oy)ans[i]=(r>=3?1:0);
				else if(ox&&oy)ans[i]=(r>=1?3:0)+(r>=2?4:0)+(r>=3?2:0);
				else ans[i]=(r>3?3:r);
			}
			else{
				if(!ox&&!oy)ans[i]=(r>1?1:0);
				else if(ox&&oy){
					ans[i]=(r>0?2:0)+(r>1?2:0);
				}
				else{
					ans[i]=(r>0?1:0)+(r>1?1:0);
				}
			}
		}
	}
	else{
		for(int i=1;i<=q;i++){
			s=qs[i],t=qt[i],r=qr[i];
			ox=qox[i],oy=qoy[i];
			if(!ox&&!oy)ans[i]=0;
			else if(ox&&oy){
				int z=lca(s,t);
				ans[i]=dep[s]+dep[t]-dep[z]*2+1;
			}
			else ans[i]=1;
		}
	}
	for(int i=1;i<=q;i++)cout<<ans[i]<<'\n';
	return 0;
}