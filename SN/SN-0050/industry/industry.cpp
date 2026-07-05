#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1e5+5;
int C,n,T,X,dep[N];
int in[N],nxt[20][N];
vector<int> v[N];
void init(int id,int fa){
	dep[id]=dep[fa]+1;
	for(int i=0;i<v[id].size();i++){
		int now=v[id][i];
		if(now==fa)continue;
		nxt[0][now]=id;init(now,id);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19;i>=0;i--){
		if(dep[nxt[i][x]]>=dep[y])x=nxt[i][x];
	}
	if(x==y)return x;
	for(int i=19;i>=0;i--){
		if(nxt[i][x]!=nxt[i][y])x=nxt[i][x],y=nxt[i][y];
	}
	return nxt[0][x];
}
const int M=2e3+5;
int a[M][M];//这个节点，(括号数量为i)的个数 
int siz[M][M];//这个节点子树内(包括自己)，.......... 
void dfs(int id,int fa){
	if(v[id].size()==1&&fa!=0){
		a[id][0]=1;siz[id][0]=1;
		return ;
	}
	for(int i=0;i<v[id].size();i++){
		int now=v[id][i];
		if(now==fa)continue;
		dfs(now,id);
		for(int j=1;j<=n;j++)a[id][j]+=a[now][j-1];
	}
	for(int i=0;i<v[id].size();i++){
		int now=v[id][i];
		if(now==fa)continue;
		dfs(now,id);
		for(int j=0;j<=n;j++)siz[id][j]+=siz[now][j];
		for(int j=1;j<=n;j++)a[id][j]+=siz[now][j-1];
	}
	for(int i=1;i<=n;i++)siz[id][i]+=a[id][i];
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C>>n;
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
		in[x]++,in[y]++;
		if(in[x]==n-1)X=x;
		if(in[y]==n-1)X=y;
	}
	init(1,0);
	for(int i=1;i<=19;i++)for(int j=1;j<=n;j++)nxt[i][j]=nxt[i-1][nxt[i-1][j]];
	cin>>T;
//	cout<<X<<endl;
	while(T--){
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		if(C==1){
			int as[4],bs[4];int ta=0,tb=0;
			if(ox==0)as[++ta]=s;
			else {
				if(s==t)as[++ta]=s;
				else if(s==X)as[++ta]=t,as[++ta]=X;
				else if(t==X)as[++ta]=s,as[++ta]=X;
				else as[++ta]=s,as[++ta]=t,as[++ta]=X;
			}
			if(oy==0)bs[++tb]=t;
			else {
				if(s==t)bs[++tb]=s;
				else if(s==X)bs[++tb]=t,bs[++tb]=X;
				else if(t==X)bs[++tb]=s,bs[++tb]=X;
				else bs[++tb]=s,bs[++tb]=t,bs[++tb]=X;
			}
			int cnt=0;
			for(int i=1;i<=ta;i++){
				for(int j=1;j<=tb;j++){
					int x=as[i],y=bs[j];
					if(x==y)
					{
						if(1<=r)++cnt;
						continue;
					}
					if(x==X){
						if(2<=r)++cnt;
					}
					else{
						if(y==X){
							if(2<=r)++cnt;
						}
						else{
							if(3<=r)++cnt;
						}
					}
				}
			}
			cout<<cnt<<endl;
		}
		else if(C==2){
			if(ox==0&&oy==0){
				if(s==t)cout<<1<<endl;
				else cout<<0<<endl;
			}
			else if(ox==1&&oy==1) {
				int d=lca(s,t);
				cout<<dep[s]-dep[d]+dep[t]-dep[d]+1<<endl;
			}
			else cout<<1<<endl;
		}
		else{
			//谁套的括号多谁大
			//节点结算子树内的，给套的括号数集体加1 
			for(int i=1;i<=n;i++)for(int j=0;j<=n;j++)siz[i][j]=a[i][j]=0;
			dfs(s,0);
			int cnt=0;
			for(int i=1;i<=n;i++){
				bool op=false;
				for(int j=n;j>=0;j--){
					if(a[t][j]==a[i][j])continue;
					if(a[t][j]<a[i][j])op=true;
					else op=false;break;
				}
				if(op)
				{
					++cnt;
					if(cnt==r)break;
				}
			}
			if(cnt<r)cout<<1<<endl;
			else cout<<0<<endl;
		}
	}
	return 0;
}
