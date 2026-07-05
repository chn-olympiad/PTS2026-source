#include <bits/stdc++.h>
using namespace std;
#define il inline
#define ps push_back
#define pp pop_back
namespace DYC{
namespace FastIO{
	const int LEN=1<<20;
	char buf[LEN],obuf[LEN],*p1=buf,*p2=buf,*p3=obuf;
	il char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,LEN,stdin),p1==p2)?EOF:*p1++;}
	il void flush(){fwrite(obuf,1,p3-obuf,stdout),p3=obuf;}
	il void pc(char x){p3-obuf==LEN?flush():void(),*p3++=x;}
	il void read(int &x){
		char ch=gc();x=0;
		while(ch< '0'||ch> '9')ch=gc();
		while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=gc();
	}
	il void read(int &x,auto &...y){read(x),read(y...);}
	il void write(int x){
		short top=0,stk[10];
		if(x<0)pc('-'),x=-x;
		do stk[top++]=x%10,x/=10;while(x);
		while(top)pc(stk[--top]|48);
		pc('\n');
	}
}
using namespace FastIO;

const int N=1e5+5,M=2e5+5;

int cnt,head[N],nxt[M],to[M],deg[N];
il void AddEdge(int u,int v){
	nxt[++cnt]=head[u],to[cnt]=v,head[u]=cnt;
	nxt[++cnt]=head[v],to[cnt]=u,head[v]=cnt;
	deg[u]++,deg[v]++;
}

int c,n,m;
namespace Sub1{
	int rt,s,t,ox,oy,r;
	vector<int>X,Y;
	il void main(){
		for(int i=1;i<=n;i++)if(deg[i]==n-1)rt=i;
		for(int i=1;i<=m;i++){
			read(s,t,ox,oy,r);
			X.clear(),Y.clear(); 
			if(ox==1){
				if(X.ps(s),s!=t){
					X.ps(t);
					if(s!=rt&&t!=rt)
						X.ps(rt);
				}
			}else X.ps(s);
			if(oy==1){
				if(Y.ps(s),s!=t){
					Y.ps(t);
					if(s!=rt&&t!=rt)
						Y.ps(rt);
				}
			}else Y.ps(t);
			int cnt=0;
			for(int x:X)for(int y:Y){
				if(x!=rt){
					     if(y==x )cnt+=r>=1;
					else if(y==rt)cnt+=r>=2;
					else          cnt+=r>=3;
				}else{
					if(y==x)cnt+=r>=1;
					else    cnt+=r>=2;
				}
			}
			write(cnt);
		}
	}
}
namespace Sub2{
	const int L=17;
	int s,t,ox,oy,r;
	int num,dep[N],dfn[N],st[L][N];
	il void Dfs(int u,int f){
		st[0][dfn[u]=++num]=f;
		for(int i=head[u],v;v=to[i],i;i=nxt[i])
			if(v!=f)dep[v]=dep[u]+1,Dfs(v,u);
	}
	il int getMin(int a,int b){
		return dfn[a]<=dfn[b]?a:b;
	}
	il void Init(){
		int lim=__lg(num);
		for(int d=1,len=1;d<=lim;d++,len<<=1)
			for(int i=num-(len<<1)+1;i>=1;i--)
				st[d][i]=getMin(st[d-1][i],st[d-1][i+len]);
	}
	il int LCA(int u,int v){
		if(u==v)return u;
		if((u=dfn[u])>(v=dfn[v]))u^=v^=u^=v;
		int d=__lg(v-u++);
		return getMin(st[d][u],st[d][v-(1<<d)+1]);
	}
	il int Dis(int u,int v){
		return dep[u]+dep[v]-(dep[LCA(u,v)]<<1);
	}
	il void main(){
		Dfs(1,0),Init();
		for(int i=1;i<=m;i++){
			read(s,t,ox,oy,r);
		 	     if(ox+oy==0)write(s==t);
			else if(ox+oy==1)write(1);
			else             write(Dis(s,t)+1);
		}
	}
}
namespace Sub3{
	const int M=2005;
	int s,t,ox,oy,r;
	int dep[M],dis[M],faz[M],nod[M],cnt[M],rk[M][M];
	vector<int>son[M],X,Y;
	il void Dfs(int u,int f){
		dep[u]=0,faz[u]=f,dis[u]=dis[f]+1;
		for(int i=head[u],v;v=to[i],i;i=nxt[i])
			if(v!=f)Dfs(v,u),dep[u]=max(dep[u],dep[v]+1);
	}
	il bool cmp1(int a,int b){
		return dep[a]<dep[b];
	}
	il bool cmp2(int a,int b){
		return son[a]<son[b];
	}
	il void getPath(int u,int v,vector<int>&p){
		p.clear();
		while(dis[u]>dis[v])p.ps(u),u=faz[u];
		while(dis[u]<dis[v])p.ps(v),v=faz[v];
		while(u!=v)p.ps(u),p.ps(v),u=faz[u],v=faz[v];
		p.ps(u);
	}
	il void main(){
		for(int x=1;x<=n;x++)nod[x]=x;
		for(int x=1;x<=n;x++){
			Dfs(x,0),sort(nod+1,nod+1+n,cmp1);
			for(int y=1;y<=n;y++)son[y].clear();
			int num=0;
			for(int i=1,lst=1;i<=n+1;i++){
				if(dep[nod[i]]==dep[nod[i-1]])continue;
				for(int p=lst;p<i;p++){
					sort(son[nod[p]].begin(),son[nod[p]].end(),greater<>());
					son[nod[p]].ps(0);
				}
				sort(nod+lst,nod+i,cmp2);
				for(int p=lst;p<i;p++){
					if(son[nod[p]]!=son[nod[p-1]])num++;
					rk[x][nod[p]]=num;
				}
				for(int p=lst;p<i;p++){
					son[nod[p]].pp(),son[faz[nod[p]]].ps(rk[x][nod[p]]);
					for(int v:son[nod[p]])son[faz[nod[p]]].ps(v);
				}
				lst=i;
			}
			for(int y=1;y<=n;y++)cnt[rk[x][y]]++;
			for(int i=num;i>=1;i--)cnt[i]+=cnt[i+1];
			for(int y=1;y<=n;y++)rk[x][y]=cnt[rk[x][y]+1]+1;
			for(int i=1;i<=num;i++)cnt[i]=0;
		}
		for(int i=1;i<=m;i++){
			read(s,t,ox,oy,r);
			getPath(s,ox?t:s,X);
			getPath(oy?s:t,t,Y);
			int cnt=0;
			for(int x:X)for(int y:Y)
				cnt+=rk[x][y]<=r;
			write(cnt);
		}
	}
}
il void main(){
	freopen("industry.in" ,"r",stdin );
	freopen("industry.out","w",stdout);
	read(c,n);
	for(int i=1,u,v;i<n;i++)read(u,v),AddEdge(u,v);
	read(m);
	if(1<=c&&c<=1)Sub1::main();
	if(2<=c&&c<=2)Sub2::main();
	if(5<=c&&c<=8)Sub3::main();
}}
int main(){DYC::main(),DYC::flush();}

