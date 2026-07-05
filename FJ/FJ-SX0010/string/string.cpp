#include<bits/stdc++.h>
constexpr int rSiz=1<<21;
char rBuf[rSiz],*p1=rBuf,*p2=rBuf;
#define gc() (p1==p2&&(p2=(p1=rBuf)+fread(rBuf,1,rSiz,stdin),p1==p2)?EOF:*p1++)
template<class T>void rd(T&x){
	char ch=gc();
	for(;ch<'0'||ch>'9';ch=gc());
	for(x=0;ch>='0'&&ch<='9';ch=gc())
		x=(x<<1)+(x<<3)+(ch^48);
}
constexpr int _=205,__=6e6+5;
int C;
int n,k,a[_],m,b[_];
std::queue<std::pair<int,int> >q;
bool vis[32769][18];
int calc(){
	int val=0;
	for(int l=0;l<m;++l)for(int r=l;r<m;++r){
		bool ok=1;
		for(int p=l;ok&&p<=r&&p-l+1<=n;++p)if(b[p]^a[p-l+1]){
			ok=0;
			if(b[p]<a[p-l+1])++val;
		}
		if(ok&&r-l+1<n)++val;
	}
	return val;
}
bool bfs(){
	for(;!q.empty();q.pop());
	int S=0;
	for(int i=0;i<n;++i)if(a[i+1])S^=(1<<i);
	q.push({S,n});
	for(;!q.empty();){
		auto pr=q.front();q.pop();
		int u=pr.first,p=pr.second;
		m=p;
		for(int i=0;i<m;++i)b[i]=(u>>i&1);
		int val=calc();
		if(val==k)return 1;
		if(val>k||p==15)continue;
		++p;
		int v=u<<1;
		if(!vis[v][p])q.push({v,p}),vis[v][p]=1;
		v=u<<1|1;
		if(!vis[v][p])q.push({v,p}),vis[v][p]=1;
		v=u;
		if(!vis[v][p])q.push({v,p}),vis[v][p]=1;
		v=u^(1<<(p-1));
		if(!vis[v][p])q.push({v,p}),vis[v][p]=1;
	}
	return 0;
}
std::basic_string<int>ans;
int t[__][2],cnt,siz[__],tot[__];
void DO(int &u,int &w,int x){
	int &v=t[u][x];
	if(!v)v=++cnt;
	u=v;++siz[u];tot[u]+=w;--w;
}
void Ins1(int x){
	int u=1,w=m-x+1;
	for(int i=x;i<=m;++i)DO(u,w,a[i]);
}
void Ins2(int x,int S,int y){
	int u=1,w=x+y+m;
	for(int i=0;i<x;++i)DO(u,w,0);
	for(int i=y-1;~i;--i)DO(u,w,S>>i&1);
	for(int i=1;i<=m;++i)DO(u,w,a[i]);
}
int Qry(){
	int u=1,val=0;
	for(int i=1;i<=n;++i){
		if(a[i])val+=tot[t[u][0]];
		u=t[u][a[i]];
		if(i<n)val+=siz[u];
	}
	return val;
}
void Diving1(){
	rd(n),rd(k);
	for(int i=1;i<=n;++i){
		char ch=gc();
		if(i==1)for(;ch^'0'&&ch^'1';ch=gc());
		a[i]=ch-'0';
	}
	if(n==1&&!a[1]){
		if(k)printf("Impossible\n");
		else printf("0\n");
		return;
	}
	if(C<=3){
		memset(vis,0,sizeof vis);
		if(!bfs())printf("Impossible\n");
		else{
			for(int i=0;i<m;++i)printf("%d",b[i]);
			printf("\n");
		}
		return;
	}
	ans.clear();
	int R=9;
	for(int p=0;p<=R;++p){
		for(int i=0,j;i<=p;++i){
			j=p-i;
			for(int S=0;S<(1<<i);++S)for(int T=0;T<(1<<j);++T){
				for(;cnt;--cnt){
					int u=cnt;
					t[u][0]=t[u][1]=siz[u]=tot[u]=0;
				}
				cnt=1;
				m=n+j;
				for(int o=0;o<j;++o)a[n+o+1]=(T>>o&1);
				for(int o=m;o;--o)Ins1(o);
				for(int o=1;o<=i;++o)Ins2(0,S>>(i-o),o);
				// if(p==8&&i==5&&j==3&&!S&&!T){
				// 	printf("%d %d %d\n",p,S,T);
				// 	for(int x=1;x<=m;++x)printf("%d",a[x]);
				// 	printf("\n%d\n",Qry());
				// }
				for(int o=0;;){
					int val=Qry();
					if(val==k){
						if(ans.empty()||o+i+m<(int)ans.size()){
							ans.clear();
							for(int x=0;x<o;++x)ans+=0;
							for(int x=0;x<i;++x)ans+=(S>>x&1);
							for(int x=1;x<=m;++x)ans+=a[x];
							break;
						}
					}
					else if(val>k)break;
					++o;Ins2(o,S,i);
				}
			}
		}
	}
	if(ans.empty())printf("Impossible\n");
	else{
		for(int x:ans)printf("%d",x);
		printf("\n");
	}
}
#define fio(x) freopen(x ".in","r",stdin);freopen(x ".out","w",stdout);
int main(){
	fio("string");
	int T;rd(C),rd(T);
	for(;T;--T)Diving1();
}