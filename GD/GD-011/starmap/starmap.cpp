#include<bits/stdc++.h>
#include"starmap.h"
namespace Kazemaru{
std::vector<int>o;
#define int long long
#define f(i,j,k) for(int i=j;i<=k;++i)
#define g(i,j,k) for(int i=j;i>=k;--i)
using namespace std;
int n,m,s,l;
const int N=555,M=5e7;
int c[M][2],tot;bool u[M];
int a[N][N],b[N][N],v[N],w[N],k;
inline void read(int N,int M,int K){f(i,0,tot)c[i][0]=c[i][1]=u[i]=0;n=N;m=M;k=K;tot=0;f(i,0,n)f(j,0,n)v[i]=w[i]=a[i][j]=b[i][j]=0;}
void dfs(int x,int i){
	if(i&&!x)return;
	if(++i>n)return u[x]?invert(o):void();
	dfs(c[x][0],i);o.push_back(i);
	dfs(c[x][1],i);o.pop_back();
}
inline void put(int done=0){
	if(done){
		f(i,1,n)if(v[i])f(j,1,n)if(v[j]&&i!=j)a[i][j]^=1;
	}
//	///////////////on tree and dont change v
//	int cnt=0;f(i,1,n)cnt+=v[i];assert(cnt==k);/////////////////////
//	///////////////
	int x=0,w;
	f(i,1,n){
		w=v[i];
		if(!c[x][w])c[x][w]=++tot;
		x=c[x][w];
	}
	u[x]^=1;
}
inline void put_k(){f(i,1,n)v[i]=(i<=k);put(1);}
inline void put_edge(int x,int y){
	f(i,1,n)v[i]=0;
	int t=v[x]=v[y]=1;
	f(i,1,k-1){while(v[t])++t;v[t]=1;}
	int done=0;
	v[x]=1;v[y]=0;put(done);if(!done)f(i,1,n)if(v[i]&&i!=x)a[i][x]^=1,a[x][i]^=1;
	v[y]=1;v[x]=0;put(done);if(!done)f(i,1,n)if(v[i]&&i!=y)a[i][y]^=1,a[y][i]^=1;
}
inline void put_sqr12(int x,int y){
	f(i,1,n)v[i]=0;
	int t=v[1]=v[2]=v[x]=v[y]=1;
	f(i,1,k-2){while(v[t])++t;v[t]=1;}
	int done=0;
	v[x]=v[y]=1;v[1]=v[2]=0;put(done);if(!done)a[x][y]^=1,a[y][x]^=1;
	v[y]=v[1]=1;v[2]=v[x]=0;put(done);if(!done)a[y][1]^=1,a[1][y]^=1;
	v[1]=v[2]=1;v[x]=v[y]=0;put(done);if(!done)a[1][2]^=1,a[2][1]^=1;
	v[2]=v[x]=1;v[y]=v[1]=0;put(done);if(!done)a[2][x]^=1,a[x][2]^=1;
}
inline void try_sqr12(int x,int y){a[x][y]^=1;a[y][x]^=1;a[y][1]^=1;a[1][y]^=1;a[1][2]^=1;a[2][1]^=1;a[2][x]^=1;a[x][2]^=1;b[x][y]^=1;}
inline void main(){
//	auto t1=clock();
//	cerr<<n<<" "<<m<<" "<<k<<" | "<<n*(n-1)/2<<" | "<<(k-1)%2<<" "<<(k*(k-1)/2)%2<<endl;
	f(i,1,n)f(j,1,n)a[i][j]|=a[j][i];
	f(i,1,n)f(j,1,n)if(i!=j)a[i][j]^=1;
	if(k==2){
		report(n*(n-1)/2);
		f(i,1,n)f(j,1,n)if(a[i][j])invert({i,j}),a[i][j]=a[j][i]=0;
//		f(i,1,n){f(j,1,n)cout<<a[i][j];cout<<endl;}cout<<endl;/////////////
		return;
	}
//	f(i,1,n){f(j,1,n)cout<<a[i][j];cout<<endl;}cout<<endl;/////////////
	int ans=n*(n-1)/2,sp=(k*(k-1)/2)%2,sx=0,sy=0,sz=0;
	m=ans-m;
	if(m%2&&sp)put_k(),m^=1;
	f(i,1,n)f(j,1,n)w[i]^=a[i][j];
	f(i,1,n)f(j,1,n)if(i!=j&&w[i]&&w[j]){
		if((k-1)%2){
			put_edge(i,j);w[i]^=1;w[j]^=1;
		}else{
			--ans;m^=1;sx=i;sy=j;
			w[i]^=1;w[j]^=1;a[i][j]^=1;a[j][i]^=1;
		}
	}
	if(m%2){
		if(sp){
			put_k();
		}else if(sx){
			ans-=1;
			if(sx>sy)swap(sx,sy); 
			sz=sx==1?sy==2?3:2:1;
//			cerr<<n<<" "<<m<<" | "<<sx<<" "<<sy<<" "<<sz<<"!!!\n";
			a[sx][sy]^=1;a[sx][sz]^=1;
			a[sy][sx]^=1;a[sy][sz]^=1;
			a[sz][sx]^=1;a[sz][sy]^=1;
		}else{
			if((k-1)%2){
				ans-=1;
				a[1][2]^=1;a[2][1]^=1;
				put_edge(1,2);
			}else{
				ans-=3;
				f(i,1,3)f(j,1,3)if(i!=j)a[i][j]^=1;
			}
		}
	}
//	f(i,1,n){f(j,1,n)cout<<a[i][j];cout<<endl;}cout<<endl;/////////////
	f(i,3,n)f(j,3,n)if(a[i][j])try_sqr12(i,j);
	f(i,3,n)f(j,3,n)if(i!=j&&a[1][i]&&a[1][j])try_sqr12(i,j),try_sqr12(j,i);
	f(i,1,n)f(j,1,n)if(b[i][j])try_sqr12(i,j),put_sqr12(i,j);
	report(ans);dfs(0,0);
//	cerr<<(sizeof(c)+sizeof(u)+sizeof(a)*2.0)/1024/1024<<endl;
//	cerr<<tot<<" "<<ans<<" hyw???\n";
//	f(i,1,n){f(j,1,n)cout<<a[i][j];cout<<endl;}cout<<endl;/////////////
//	f(i,1,n)f(j,1,n)if(i<j&&a[i][j])cout<<i<<" "<<j<<endl;
//	f(i,1,n)f(j,1,n)assert(!a[i][j]);
//	auto t2=clock();
//	cerr<<n<<" "<<tot<<" | "<<"use:"<<(t2-t1)*1.0/1000<<" | "<<(sizeof(c)+sizeof(u)+sizeof(a)*3.0)/1024/1024<<endl;
}
#undef int
#undef f
#undef g
}
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
	Kazemaru::read(n,m,k);
	for(int i=1;i<=m;++i)Kazemaru::a[u[i-1]][v[i-1]]=1;
	Kazemaru::main();
}
