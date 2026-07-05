//GZ-023
//罗悦辉 毕节梁才学校  
#include<bits/stdc++.h>
using namespace std;
int c;

//恭喜自己收获 today 第一个且唯一一个 16 分！！！ 
//烟花乱炸 ！！！ 

int n,m;
const int N=1e5+10;

int to[N<<1];
int nt[N<<1];
int h[N];
int idx;

inline void add(int x,int y){
	to[idx]=y;
	nt[idx]=h[x];
	h[x]=idx;
	idx++;
}

bool v[N];
int root;

inline int read(){
	int x=0;
	char ch=0;
	while(ch<'0'||'9'<ch) ch=getchar();
	while('0'<=ch&&ch<='9') x=(x<<1)+(x<<3)+ch-'0',ch=getchar();
	return x;
}

vector<int> ru,chu;
vector<int> pt[2010];
int depth[N];

void dfs(int u,int fa){
	bool f=false;
	for(int i=h[u];i!=-1;i=nt[i]){
		int j=to[i];
		if(j==fa) continue;
		dfs(j,u);
		depth[u]=max(depth[u],depth[j]+1);
		pt[u].push_back(j);
		f=true;
	}
	if(!f) pt[u].push_back(0),depth[u]=1;
}

bool deng(int a,int b){
	if(depth[a]!=depth[b]) return false;
	if((int)pt[a].size()!=(int)pt[b].size()) return false; 
	if(depth[a]==depth[b]&&depth[a]==1) return true;
	if(depth[a]==2) return (int)pt[a].size()==(int)pt[b].size();
	for(int i=0;min( (int)pt[a].size() , (int)pt[b].size() );i++){
		if(!deng(pt[a][i],pt[b][i])) return false;
	}
	return true;
}

bool cmp(int a,int b){
	if(depth[a]==depth[b]&&depth[a]==1) return false;
	if(depth[a]!=depth[b]) return depth[a]>depth[b];
	else if(depth[a]==2) return (int)pt[a].size()>pt[b].size();
	for(int i=0;i<min( (int)pt[a].size() , (int)pt[b].size() );i++){
		if(!deng(pt[a][i],pt[b][i])) return cmp(pt[a][i],pt[b][i]);
	}
	return (int)pt[a].size()>(int)pt[b].size();
}

void paixu(int u,int fa){
	if(depth[u]<=2) return ;
	for(int i=h[u];i!=-1;i=nt[i]){
		int j=to[i];
		if(j==fa) continue;
		paixu(j,u);
	}
	if(depth[u]==3){
		sort(pt[u].begin(),pt[u].end(),cmp);
	}
}

int dian[N];

int zu[N][25];
int deep[N];
int ju[N];

void zuxian(int u,int fa){
	zu[u][0]=fa;
	for(int k=1;k<=20;k++) zu[u][k]=zu[zu[u][k-1]][k-1];
	deep[u]=deep[fa]+1;
	
	for(int i=h[u];i!=-1;i=nt[i]){
		int j=to[i];
		if(j==fa) continue;
		zuxian(j,u);
	}
}

inline int LCA(int x,int y){
	if(deep[x]<deep[y]) swap(x,y);
	for(int k=20;k>=0;k--){
		if(deep[y]<=deep[zu[x][k]]) x=zu[x][k];
	}
	if(x==y) return x;
	for(int k=20;k>=0;k--){
		if(zu[x][k]!=zu[y][k]) x=zu[x][k],y=zu[y][k];
	} 
	return zu[x][0];
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	memset(h,-1,sizeof(h));
	c=read();
	
	n=read();
	for(int i=1;i<n;i++){
		int x=read(),y=read();
		if(v[x]&&!root) root=x;
		else if(v[y]&&!root) root=y; 
		v[x]=true,v[y]=true;
		add(x,y),add(y,x);
	}
	
	m=read();
	zuxian(1,-1);
	for(int kt=1;kt<=m;kt++){
		int s=read(),t=read(),ox=read(),oy=read(),r=read();
		
		if(c==2){if(ox&&oy){
				int anc=LCA(s,t);
				printf("%d\n",deep[s]+deep[t]-2*deep[anc]+1);
			}
			else printf("%d\n",(s==t)||(ox||oy)?1:0);
			
			continue;
		}
		
		ru.clear(),chu.clear();
		if(c==1){
			int ans=0;
			
			if(s==t) ru.push_back(s),chu.push_back(t);
			else{
				if(ox==0) ru.push_back(s);
				else {
					if(s!=root&&t!=root) ru.push_back(s),ru.push_back(t),ru.push_back(root);
					else ru.push_back(s),ru.push_back(t);
				}
				if(oy==0) chu.push_back(t);
				else {
					if(s!=root&&t!=root) chu.push_back(s),chu.push_back(t),chu.push_back(root);
					else chu.push_back(s),chu.push_back(t);
				}
			}
			
			for(int i=0;i<(int)ru.size();i++){
				for(int j=0;j<(int)chu.size();j++){
					int t=0;
					if(ru[i]==chu[j]) t=1;
					else if(ru[i]==root||chu[j]==root) t=2;
					else t=3;
				ans+=t<=r;
				}
			}
			
			printf("%d\n",ans);
			continue;
		}
		
		else if(5<=c&&c<=8){
			if(s==t){
				printf("%d\n",(int)(1<=r));
			}
			ru.push_back(s),chu.push_back(t);
			dfs(s,-1);
//			for(int i=1;i<=n;i++){
//				printf("%d ",depth[i]);
//			}
//			puts("");
			paixu(s,-1);
			for(int i=1;i<=n;i++) dian[i]=i;
			sort(dian+1,dian+n+1,cmp);
			int pai=1;
			
//			for(int i=1;i<=n;i++) printf("%d ",dian[i]);
//			puts("");
			
			for(int i=2;i<=n;i++){
				if(!deng(dian[i],dian[i-1])) pai++;
				if(dian[i]==t) {
					printf("%d\n",(int)(pai<=r));
					break;
				}
			}
		} 
		
	}
	
	return 0;
}
