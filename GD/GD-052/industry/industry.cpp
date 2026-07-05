#include<bits/stdc++.h>
#define ll long long
#define vi vector<int>
#define fr(i,a,b) for(int i=a;i<=b;i++)
#define rf(i,a,b) for(int i=a;i>=b;i--)
int read(){
	int num=0;
	char ch;ch=getchar();
	while(ch<48||ch>57)ch=getchar();
	while(ch>47&&ch<58){
		num=(num<<1)+(num<<3)+(ch^48);
		ch=getchar();
	}return num;
}
char Begin;
using namespace std;
const int N=1e5+15;
vi e[N];
int tid,n,Q;
int lo[N*2],w[25];
int mn[N*2][25],st;
int up[N],dep[N],fir[N];
void dg(int x,int fa){
	up[x]=fa;dep[x]=dep[fa]+1;
	mn[++st][0]=dep[x],fir[x]=st;
	for(int i:e[x]){
		if(i==fa)continue;
		dg(i,x),mn[++st][0]=dep[x];
	}
}
namespace Subtask1{
	const int M=5005;
	int f[M][M];
	int s[N],Sz,to[N];
	vi d,v[N];
	struct node{int x;};
	bool operator<(node x,node y){return v[x.x]>v[y.x];}
	bool cmp(int x,int y){return x>y;}
	priority_queue<node>q;
	void dg1(int x,int fa){
		up[x]=fa;
		dep[x]=dep[fa]+1;
		v[x].clear(),s[x]=0;
		for(int i:e[x]){
			if(i==fa)continue;
			dg1(i,x),s[x]++;
		}if(!s[x])q.push({x});
	}
	void work(){
		fr(rt,1,n){
			while(!q.empty())q.pop();
			fr(i,0,n)s[i]=0;
			dg1(rt,0);Sz=0;
			int sz=0;
			while(!q.empty()){
				node now=q.top();Sz++;
				while(!q.empty()&&v[q.top().x]==v[now.x]){
					int fa=up[q.top().x];f[rt][q.top().x]=Sz;
					q.pop();sz++;
					if(!fa)continue;
					v[fa].push_back(Sz);
					if(!(--s[fa])){
						stable_sort(v[fa].begin(),v[fa].end(),cmp);
						q.push({fa});
					}
				}to[Sz]=n-sz+1;
			}
			fr(i,1,n)f[rt][i]=to[f[rt][i]];
		}
		while(Q--){
			int u=read(),v=read();
			int U=read(),V=read();
			int t=read(),ans=0;
			if(U==0&&V==0){
				ans+=(f[u][v]<=t);
				printf("%d\n",ans);
				continue;
			}
			d.clear();
			int p=u,q=v;
			while(dep[p]>dep[q])
				d.push_back(p),p=up[p];
			while(dep[q]>dep[p])
				d.push_back(q),q=up[q];
			while(p!=q){
				d.push_back(p),p=up[p];
				d.push_back(q),q=up[q];
			}d.push_back(p);
			if(U==0&&V==1)for(int i:d)ans+=(f[u][i]<=t);
			if(U==1&&V==0)for(int i:d)ans+=(f[i][v]<=t);
			if(U==1&&V==1)for(int i:d)for(int j:d)ans+=(f[i][j]<=t);
			printf("%d\n",ans);
		}exit(0);
	}
}
namespace Subtask2{
	bool check(){
		fr(i,1,n)if(e[i].size()==n-1)return 1;
		return 0;
	}
	int rt;vi d;
	int val(int u,int v){
		if(u==rt)return 1+(v!=rt);
		if(v==rt)return 2;
		if(v==u)return 1;
		return 3;
	}
	void work(){
		fr(i,1,n)if(e[i].size()>1)rt=i;
		dg(rt,0);
		while(Q--){
			int u=read(),v=read();
			int U=read(),V=read();
			int t=read(),ans=0;
			if(U==0&&V==0){
				printf("%d\n",(val(u,v)<=t));
				continue;
			}
			d.clear();
			int p=u,q=v;
			while(dep[p]>dep[q])
				d.push_back(p),p=up[p];
			while(dep[q]>dep[p])
				d.push_back(q),q=up[q];
			while(p!=q){
				d.push_back(p),p=up[p];
				d.push_back(q),q=up[q];
			}d.push_back(p);
			if(U==0&&V==1)for(int i:d)ans+=(val(u,i)<=t);
			if(U==1&&V==0)for(int i:d)ans+=(val(i,v)<=t);
			if(U==1&&V==1)for(int i:d)for(int j:d)ans+=(val(i,j)<=t);
			printf("%d\n",ans);
		}exit(0);
	}
}
namespace Subtask3{
	int dis(int l,int r){
		int s=dep[l]+dep[r];
		l=fir[l],r=fir[r];
		if(l>r)l^=r^=l^=r;
		int x=lo[r-l+1];
		return s-2*min(mn[l][x],mn[r-w[x]+1][x])+1;
	}
	void work(){
		dg(1,0);
		lo[0]=-1;fr(i,0,20)w[i]=1<<i;
		fr(i,1,st)lo[i]=lo[i>>1]+1;
		fr(k,1,20)fr(i,1,st-w[k]+1)
			mn[i][k]=min(mn[i][k-1],mn[i+w[k-1]][k-1]);
		while(Q--){
			int u=read(),v=read();
			int U=read(),V=read();
			int t=read(),ans=0;
			if(U==0&&V==0){
				printf("%d\n",(u==v));
				continue;
			}
			if(U==0&&V==1)ans=1;
			if(U==1&&V==0)ans=1;
			if(U==1&&V==1)ans=dis(u,v);
			printf("%d\n",ans);
		}exit(0);
	}
}
namespace Subtask4{
	int dfa,fr[2],mx[N],w[N];
	void dg1(int x,int fa){
		w[x]=x,mx[x]=0;
		for(int i:e[x]){
			if(i==fa)continue;
			dg1(i,x);
			if(dfa<mx[x]+mx[i]+1){
				dfa=mx[x]+mx[i]+1;
				fr[0]=w[x],fr[1]=w[i];
			}
			if(mx[x]<mx[i]+1){
				mx[x]=mx[i]+1;
				w[x]=w[i];
			}
		}
	}
	void dg2(int x,int fa){
		up[x]=fa;
		for(int i:e[x]){
			if(i==fa)continue;
			dg2(i,x);
		}
	}
	int s[N],Sz,to[N],f[N];
	vi d,v[N];
	struct node{int x;};
	bool operator<(node x,node y){return v[x.x]>v[y.x];}
	bool cmp(int x,int y){return x>y;}
	priority_queue<node>q;
	void dg3(int x,int fa){
		up[x]=fa;
		dep[x]=dep[fa]+1;
		v[x].clear(),s[x]=0;
		for(int i:e[x]){
			if(i==fa)continue;
			dg3(i,x),s[x]++;
		}if(!s[x])q.push({x});
	}
	int dis(int l,int r){
		int s=dep[l]+dep[r];
		l=fir[l],r=fir[r];
		if(l>r)l^=r^=l^=r;
		int x=lo[r-l+1];
		return s-2*min(mn[l][x],mn[r-w[x]+1][x])+1;
	}
	void work(){
		dg1(1,0);dg2(fr[0],0);
		int rt=fr[1];
		fr(i,1,dfa/2)rt=up[rt];
		if(dfa&1){
			int a1=rt,a2=up[rt];
			dg(rt,0);
			lo[0]=-1;fr(i,0,20)w[i]=1<<i;
			fr(i,1,st)lo[i]=lo[i>>1]+1;
			while(Q--){
				int u=read(),v=read();
				int U=read(),V=read();
				int t=read();
				if(u==v){puts("1");continue;}
				if(up[u]==v){puts("1");continue;}
				if(a1==u&&a2==v){puts("1");continue;}
				if(a2==u&&a1==v){puts("1");continue;}
				puts("0");
			}
		}else{
			dg(rt,0);dg3(rt,0);
			Sz=0;
			int sz=0;
			while(!q.empty()){
				node now=q.top();Sz++;
				while(!q.empty()&&v[q.top().x]==v[now.x]){
					int fa=up[q.top().x];f[q.top().x]=Sz;
					q.pop();sz++;
					if(!fa)continue;
					v[fa].push_back(Sz);
					if(!(--s[fa])){
						stable_sort(v[fa].begin(),v[fa].end(),cmp);
						q.push({fa});
					}
				}to[Sz]=n-sz+1;
			}
			fr(i,1,n)f[i]=to[f[i]];
			lo[0]=-1;fr(i,0,20)w[i]=1<<i;
			fr(i,1,st)lo[i]=lo[i>>1]+1;
			while(Q--){
				int u=read(),v=read();
				int U=read(),V=read();
				int t=read();
				if(u==v){puts("1");continue;}
				if(up[u]==v){puts("1");continue;}
				if(u==rt&&f[v]==2){puts("1");continue;}
				puts("0");
			}
		}exit(0);
	}
}
char End;
int main(){
	cerr<<(&End-&Begin)/1024/1024<<endl;
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	tid=read(),n=read();
	fr(i,2,n){
		int p=read(),q=read();
		e[p].push_back(q);
		e[q].push_back(p);
	}
	Q=read();
	if(Subtask2::check())Subtask2::work();
	if(tid==2)Subtask3::work();
	if(tid==3)Subtask4::work();
	if(tid==4)Subtask4::work();
	Subtask1::work();
}