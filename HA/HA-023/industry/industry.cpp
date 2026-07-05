#include<bits/stdc++.h>
using namespace std;
#define intt long long
namespace IO{
	inline intt read(){
		intt x=0,f=1;char ch=getchar();
		for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
		for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+ch-'0';
		return x*f;
	}
	inline void write(intt x){
		if(x<0)putchar('-'),x=-x;
		if(x>9)write(x/10);
		putchar(x%10+'0');return;
	}
	inline void print(intt x,intt fl){
		write(x);if(fl)putchar('\n');
		else putchar(' ');return;
	}
}using namespace IO;
namespace Code{
	#define For(i,a,b) for(int i=a;i<=b;i++)
	#define Rep(i,a,b) for(int i=a;i>=b;i--)
	#define mk make_pair
	#define pb push_back
	typedef pair<intt,intt>PII;
	typedef vector<intt>Vntt;
	const intt N=1e5+10;
	intt h[N],ver[N*2],next[N*2],idx;
	inline void add(intt u,intt v){
		ver[idx]=v;next[idx]=h[u];
		h[u]=idx++;return;
	}
	intt siz[N],son[N],dep[N],fa[N];
	inline void dfs1(intt u,intt f){
		fa[u]=f;siz[u]=1;dep[u]=dep[f]+1;
		for(int i=h[u];~i;i=next[i]){
			intt v=ver[i];if(v==f)continue;
			dfs1(v,u);siz[v]+=siz[u];
			if(siz[v]>siz[son[u]])son[u]=v;
		}return;
	}
	intt top[N];
	inline void dfs2(intt u,intt tp){
		top[u]=tp;if(!son[u])return;
		dfs2(son[u],tp);
		for(int i=h[u];~i;i=next[i]){
			intt v=ver[i];
			if(v==fa[u])continue;
			if(v==son[u])continue;
			dfs2(v,v);
		}return;
	}
	inline intt lca(intt u,intt v){
		while(top[u]!=top[v]){
			if(dep[top[u]]<dep[top[v]])swap(u,v);
			u=fa[top[u]];
		}if(dep[u]>dep[v])swap(u,v);
		return u;
	}
	inline intt dist(intt u,intt v){
		return dep[u]+dep[v]-2*dep[lca(u,v)];
	}
	
	Vntt A[N];
	inline void calc(intt u,intt fa){
		
		for(int i=h[u];~i;i=next[i]){
			
		}
	}
	inline void main(){
		intt c=read();
		memset(h,-1,sizeof(h));
		intt n=read();
		For(i,2,n){
			intt u=read(),v=read();
			add(u,v);add(v,u);
		}
		if(c==1){
			intt X=0;
			For(u,1,n){
				intt cnt=0;
				for(int i=h[u];~i;i=next[i]){
					cnt++;
				}
				if(cnt==n-1)X=u;
			}
			dfs1(X,0);dfs2(X,X);
			intt q=read();
			while(q--){
				intt s=read(),t=read(),o1=read(),o2=read(),r=read();
				if(o1==0&&o2==0){
					if(s==X){
						if(t==X&&r>=1)print(1,1);
						else if(t!=X&&r>=2)print(1,1);
						else print(0,1);
					}
					else{
						if(t==X&&r>=2)print(1,1);
						else if(t==s&&r>=1)print(1,1);
						else if(t!=X&&t!=s&&r>=3)print(1,1);
						else print(0,1); 
					}
				}
				else if(o1==0||o2==0){
					if(dist(s,t)==2){
						if(r>=3)print(3,1);
						else if(r>=2)print(2,1);
						else if(r>=1)print(1,1);
						else print(0,1);
					}
					else if(dist(s,t)==1){
						if(r>=2)print(2,1);
						else if(r>=1)print(1,1);
						else print(0,1); 
					}
					else{
						print(1,1);
					}
				}
				else{
					if(dist(s,t)==2){
						if(r>=3)print(9,1);
						else if(r>=2)print(7,1);
						else if(r>=1)print(3,1);
						else print(0,1);
					}
					else if(dist(s,t)==1){
						if(r>=2)print(4,1);
						else if(r>=1)print(2,1);
						else print(0,1); 
					}
					else{
						print(1,1);
					}	
				}
			}
		}
		else if(c==2){
			dfs1(1,0);dfs2(1,1);
			intt q=read();
			while(q--){
				intt s=read(),t=read(),o1=read(),o2=read(),r=read();
				if(o1==0&&o2==0)print(s==t,1);
				else if(o1==0||o2==0)print(1,1);
				else print(dist(s,t)+1,1);
			} 
		}
		else{
			dfs1(1,0);dfs2(1,1);
			intt q=read();
			while(q--){
				intt s=read(),t=read(),o1=read(),o2=read(),r=read();
				if(s==t)print(1,1);
				else{
					if(dist(s,t)>1)print(0,1);
					else{
						if(dep[s]>dep[t]){
							intt Max=0;
							for(int i=h[s];~i;i=next[i]){
								if(ver[i]==fa[s])continue;
								Max=max(Max,siz[ver[i]]);								
							}
							if(n-siz[s]>=Max){
								print(1,1);
							} 
							else{
								print(0,1);
							}
						}
						else{
							intt Max=n-siz[s];
							for(int i=h[s];~i;i=next[i]){
								if(ver[i]==fa[s])continue;
								Max=max(Max,siz[ver[i]]); 
							}
							if(Max==siz[t]){
								print(1,1);
							}
							else print(0,1);
						}
					}
				}
			} 
		}
		return;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	Code::main();return 0;
}

