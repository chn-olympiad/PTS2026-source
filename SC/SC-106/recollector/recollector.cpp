#include<bits/stdc++.h>
#define int long long
#define wl while
#define fi first
#define se second
//#define pr puts/
#define pb push_back
#define me(a,b) memset(a,b,sizeof(a))
#define rep(i,l,r,x) for(int i=(l);i<=(r);i+=(x))
#define tep(x,ch) for(auto x:ch)
using namespace std;
const int M=5e3+110,mod=998244353;
inline int read(){
	int sum=0,k=1;char c=getchar();
	wl(c>'9'||c<'0'){if(c=='-')k=-1;c=getchar();}
	wl(c>='0'&&c<='9'){sum=sum*10+c-48;c=getchar();}
	return sum*k;
}inline void wr(int x){printf("%lld",x);}

inline int qp(int x,int y,int res=1){
	wl(y){
		if(y&1) res=res*x%mod;
		x=x*x%mod;y>>=1;
	}return res;
}

int c,t;
//测试编号，测试组数
int n,ans,Siz[M];
bitset<M>vis[M];
int cnt[M][M],Ed[M][M],ed[M],Len[M][M],len[M];
//inline void dfs(int u,int f){
//	Siz[u]=1;
//	if(Ed[u].size()==1&&f!=0) 
//		return len[u].insert(1),cnt[u][1]=1,void();
//	tep(v,Ed[u]) if(v!=f){
//		dfs(v,u);
//		if(Siz[u]==1){
//			tep(x,len[v]) len[u].insert(x+1),cnt[u][x+1]=cnt[v][x];
//		}else{
//			rep(i,1,n,1) us[i]=0;
//			tep(x,len[v]) tep(y,len[u]){
//				int cx=cnt[v][x],cy=cnt[u][y];
//				int gx=Siz[v],   gy=Siz[u]-1;
//				int gg=cx*cy%mod;//遇到这种情况的概率
//				cout<<"u:"<<u<<" v:"<<v<<" x:"<<x<<" y:"<<y<<" cx:"<<cx<<" cy:"<<cy<<" gx:"<<gx<<" gy:"<<gy<<" gg:"<<gg<<'\n';
//				ans+=gg*gy%mod*(x*qp(x+y-1,mod-2)%mod)%mod;//取v的贡献
//				ans%=mod;
//				ans+=gg*gx%mod*((y-1)*qp(x+y-1,mod-2)%mod)%mod;
//				ans%=mod;
//				cout<<"ans:"<<ans<<'\n';
//				us[x+1]+=x*(qp(x+y-1,mod-2))%mod;
//				us[x+1]%=mod;
//				us[y]+=(y-1)*qp(x+y-1,mod-2)%mod;
//				us[y]%=mod;
//			}
//			tep(x,len[v]) len[u].insert(x+1);
//			tep(x,len[u]) cnt[u][x]=us[x];
//		}
//		Siz[u]+=Siz[v];
//	}
//	
//}
int uh[M];
inline void ds(int u,int x,int ct,int vl,int f,bool ok){
//	cout<<"u:"<<u<<" x:"<<x<<" Ed[u][x]:"<<Ed[u][x]<<" f:"<<f<<'\n';
	if(Ed[u][x]==f) return ds(u,x+1,ct,vl,f,1),void();
	
	rep(i,1,len[Ed[u][x]],1){
		int val=Len[Ed[u][x]][i],Cnt=cnt[Ed[u][x]][val];
//		cout<<"val:"<<val<<" Cnt:"<<Cnt<<'\n';
		uh[x]=i;
		if((x==ed[u])||((x==(ed[u]-1))&&(!ok))){
//			cout<<"u:"<<u<<" x:"<<x<<'\n';
			int tvl=vl,tct=ct;
			vl+=val;ct*=Cnt;ct%=mod;
			rep(j,1,ed[u],1){
				if(Ed[u][j]==f) continue;
				int v=Ed[u][j],vv=Len[Ed[u][j]][uh[j]];
//				cout<<"v:"<<v<<" vv:"<<vv<<" ct:"<<ct<<" vl:"<<vl<<'\n';
				int gx=ct*vv%mod*qp(vl,mod-2)%mod*(Siz[u]-Siz[v]-1)%mod;
//				cout<<"Siz:"<<Siz[u]-Siz[v]-1<<'\n';
				ans=ans+gx;ans%=mod;
//				cout<<"________________"<<'\n';
//				cout<<"ans:"<<ans<<'\n';
//				cout<<"________________"<<'\n';
				if(!vis[u][vv+1]) vis[u][vv+1]=1,Len[u][++len[u]]=vv+1;
				cnt[u][vv+1]+=ct*vv%mod*qp(vl,mod-2)%mod;
				cnt[u][vv+1]%=mod;
			}
			vl=tvl,ct=tct;
		}else{
			uh[x]=i;
			ds(u,x+1,ct*Cnt%mod,vl+val,f,ok);
		}
	}
}
inline void df(int u,int f){
	Siz[u]=1;
	if(ed[u]==1&&f!=0) return len[u]=1,Len[u][1]=1,cnt[u][1]=1,void();
	rep(i,1,ed[u],1){
		int v=Ed[u][i];
		if(v==f) continue;
		df(v,u);Siz[u]+=Siz[v];
	}
	ds(u,1,1,0,f,0);
	
}
inline void work(){
	n=read();ans=0;
	rep(i,1,n,1){
		ed[i]=len[i]=0;vis[i]=0;
		Siz[i]=0;
		rep(j,1,n,1) cnt[i][j]=0,Ed[i][j]=0,Len[i][j]=0;
	}
	Ed[1][++ed[1]]=0;
	rep(i,2,n,1){
		int x=read(),y=read();
		Ed[x][++ed[x]]=y;
		Ed[y][++ed[y]]=x;
	}
	df(1,0);
	wr(ans);cout<<'\n';
}
inline void test(int x){int T=x;wl(T--)work();}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	test(t);
//	cout<<(21)*qp(5,mod-2)%mod<<'\n';
	return 0;
}
/*
省选开始罚坐
t1上来期望？？？不嘻嘻
5个小时拼50分，球球了
首先考虑暴力
对于一个节点我们记录一个vis，一个cnt
表示可能长度与出现的次数。。。。。。
把所有可能出现的权值和次数记录下来？
对于一次合并，如果有选一个点，那么对答案的贡献就是对其他点子树的答案贡献+1
这个如果是树剖的话可以做到 n^2 \log n 的优秀时间
额，其实也可以树上背包，那么大概也就是 n^2 的复杂度吧
考虑手摸一下正确性
有道理，不能直接+1，有限制的。。。。。。
等等，为啥树剖
我们直接考虑用Siz累计答案。。。。。。
6，怎么拼来拼去是错的，先把2^n暴力打了（
现在有28分，力竭了（（（
孩子们，是菊花图，哈哈哈
335503363355033633550336335503363355033633550336335503363355033633550336335503363355033633550336
3355033633550336335503363355033633550336335503363355033633550336335503363355033633550336
33550336335503363355033633550336335503363355033633550336335503363355033633550336
335503363355033633550336335503363355033633550336335503363355033633550336
3355033633550336335503363355033633550336335503363355033633550336
33550336335503363355033633550336335503363355033633550336
335503363355033633550336335503363355033633550336
3355033633550336335503363355033633550336
33550336335503363355033633550336
335503363355033633550336
3355033633550336
33550336
998244353998244353998244353998244353998244353998244353998244353998244353998244353998244353998244353
998244353998244353998244353998244353998244353998244353998244353998244353998244353998244353
998244353998244353998244353998244353998244353998244353998244353998244353
998244353998244353998244353998244353998244353998244353998244353
998244353998244353998244353998244353998244353998244353
998244353998244353998244353998244353998244353
998244353998244353998244353998244353
998244353998244353998244353
998244353998244353
998244353
*/
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
/*
0 1
5
1 2
1 3
2 4
2 5

*/

/*
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/