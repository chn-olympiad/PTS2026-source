#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){char ch=getchar();int f=1;while(ch>'9'||ch<'0'){if(ch=='-')f=-1;ch=getchar();}ll x=0;while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}return x*f;}
inline void write(ll x){if(x<0){putchar('-');x=-x;}if(x<10){putchar(x+'0');return;}write(x/10);putchar(x%10+'0');}
int c;
int n;
const int N=100005;
vector<int> e[N];
int m;
int s,t,ox,oy,r;
int ans;
int depth[N];
int f[N][20];

void dfs(int u,int fa){
	f[u][0]=fa;
	for(int v:e[u]){
		if(v==fa)continue;
		depth[v]=depth[u]+1;
		dfs(v,u);
	}
}
int h;
void init(){
	h=log2(n);
	for(int j=1;j<=h;j++){
		for(int i=1;i<=n;i++){
			f[i][j]=f[f[i][j-1]][j-1];
		}
	}
}
int lca(int x,int y){
	if(depth[x]<depth[y])swap(x,y);
	for(int j=h;j>=0;j--){
		if(depth[f[x][j]]>=depth[y]){
			x=f[x][j];
		}
	}
	if(x==y)return x;
	for(int j=h;j>=0;j--){
		if(f[x][j]!=f[y][j]){
			x=f[x][j];y=f[y][j];
		}
	}
	return f[x][0];
}
int b[N];
int rt;
int dis(int x,int y){
	int l=lca(x,y);
	return depth[x]+depth[y]-depth[l]-depth[f[l][0]];
}
vector<int> pthx,pthy;
vector<int> a[15];
vector<string> tmp;
string id[15];
int son[15];
void dfs2(int u,int fa){
	if(!son[u]){
		tmp.push_back("0");
	}
	else{
		string s=id[u];
		for(int i=0;i<s.size();i++){
			if(s[i]=='0')s[i]='1';
		}
		tmp.push_back(s);
	}
	
	for(int v:e[u]){
		if(v==fa)continue;
		dfs2(v,u);
	}
}
bool cmp(string x,string y){
	return x>y;
}
void dfs1(int u,int fa){
	for(int v:e[u]){
		if(v==fa)continue;
		son[u]++;
		dfs1(v,u);
		for(int op:a[v]){
			a[u].push_back(op);
		}
	}
	if(son[u]){
		tmp.clear();
		for(int v:e[u]){
			dfs2(v,u);
		}
		sort(tmp.begin(),tmp.end(),cmp);
		for(string s:tmp){
			id[u]+=s;
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		e[u].push_back(v);
		e[v].push_back(u);
		if(c==1){
			b[u]++;b[v]++;
		}
	} 
	if(c==1){
		for(int i=1;i<=n;i++){
			if(b[i]==n-1)rt=i;
		}
	}
	else{
		rt=1;
	}
	depth[rt]=1;
	dfs(rt,0);
	init();
	m=read();
	while(m--){
		s=read();t=read();ox=read();oy=read();r=read();
		ans=0;
		if(c==1){
			pthx.clear();
			pthy.clear();
			pthx.push_back(s);
			pthy.push_back(t);
			if(s!=t){
				if(ox){
					if(s==rt){
						pthx.push_back(t);
					}
					else{
						pthx.push_back(rt);
						if(t!=rt)pthx.push_back(t);
					}
				}
				if(oy){
					if(t==rt){
						pthy.push_back(s);
					}
					else{
						pthy.push_back(rt);
						if(s!=rt)pthy.push_back(s);
					}
				}
			}
//			cout<<pthx.size()<<"??"<<pthy.size();
			for(int x:pthx){
				for(int y:pthy){
					if(dis(x,y)<=r){
						ans++;
					}
				}
			}
		}
		else if(c==2){
			if(ox==0){
				if(oy==0){
					if(s==t)ans=1;
				}
				else{
					ans=1;
				}
			}
			else{
				if(oy==0){
					ans=1;
				}
				else{
					int l=lca(s,t);
					ans=depth[s]+depth[t]-depth[l]-depth[f[l][0]];
				}
			}
		}
		else if(c<=4){
			if(s==t){
				ans=1;
			}
			else{
				int len=dis(s,t);
				if(len==2){
					
				}
			}
		}
		else if(c<=6){
			for(int i=1;i<=n;i++){
				a[i].clear();
				son[i]=0;
				id[i]="";
			}
			dfs1(s,0);
			tmp.clear();
			for(int i=1;i<=n;i++){
				tmp.push_back(id[i]);
			}
			sort(tmp.begin(),tmp.end(),cmp);
			int cnt=0;
			for(string s:tmp){
				cnt++;
				if(s==id[t])break;
			}
			if(cnt<=r)ans=1;
		}
		else continue;
		write(ans);
		puts("");
	}
	
	return 0;
}
/*

*/

