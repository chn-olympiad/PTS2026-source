#include<bits/stdc++.h>
using namespace std;
#define int long long
#define f(i,j,k) for(int i=j;i<=k;++i)
#define g(i,j,k) for(int i=j;i>=k;--i)
int n,m,s,l;
inline int read(){
	int x=0,f=0;char ch=getchar();
	for(;'0'>ch||ch>'9';ch=getchar())if(ch=='-')f=1;
	for(;'0'<=ch&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+(ch^48);
	return f?-x:x;
}
void write(int x){if(x>9)write(x/10);putchar(x%10+48);}
const int N=5555,mo=998244353;
inline int ksm(int x,int p=mo-2,int y=1){for(;p;p/=2,x=x*x%mo)if(p&1)y=x*y%mo;return y;}
int a[N],b[N],c[N],jc[N],ny[N],f[N][N],F[N],G[N],H[N];
vector<int>q[N];
inline void del(int*f,int n,int*G,int m){
	f(i,0,n)F[i]=f[i],H[i]=0;
	while(m>=0&&!G[m])--m;
	if(m<0)return;int u=ksm(G[m]);
	g(i,n,m){
		H[i-m]=F[i]*u%mo;
		f(j,0,m)F[i-m+j]=(F[j+i-m]+mo-G[j]*H[i-m]%mo)%mo;
	}
//	cout<<"-----{\n";
//	f(i,0,n)cout<<f[i]<<" ";cout<<endl;
//	f(i,0,m)cout<<G[i]<<" ";cout<<endl;
//	f(i,0,n)cout<<H[i]<<" ";cout<<endl; 
//	cout<<"-----}\n";
}
void dfs(int x,int fa){
	c[x]=1;
	for(int y:q[x])if(y!=fa){
		dfs(y,x);c[x]+=c[y];
		if(c[b[x]]<c[y])b[x]=y;
	}
	if(!b[x]){f[x][1]=1;return;}
	int z=b[x],Y=0;G[0]=1;
	for(int y:q[x])if(y!=fa&&y!=z){
		int*F=f[y],X=c[y];
		f(i,0,X)if(F[i])f(j,0,Y)if(G[j])H[i+j]+=F[i]*G[j]%mo;
		Y+=X;
		f(i,0,Y)G[i]=H[i]%mo,H[i]=0;
	}
	{
		int*F=f[z],X=c[z],p,q;
		f(i,0,X)if(F[i])f(j,0,Y)if(G[j]){
			p=F[i]*G[j]%mo;q=p*i%mo*ny[i+j]%mo;
			f[x][i+1]+=q;a[z]+=q;H[i+j]+=p;
		}
		Y+=X;
		f(i,0,Y)G[i]=H[i]%mo,H[i]=0;
	}
	for(int y:q[x])if(y!=fa&&y!=z){
		int*F=f[y],X=c[y],p,q;del(G,Y,F,X);
		f(i,0,X)if(F[i])f(j,0,Y)if(H[j]){
			p=F[i]*H[j]%mo;q=p*i%mo*ny[i+j]%mo;
			f[x][i+1]+=q;a[y]+=q;
		}
		f(i,0,Y)H[i]=0;
	}
	++Y;
	f(i,0,Y)f[x][i]%=mo;
}
inline void doing(){
	n=read();
	jc[0]=1;
	f(i,1,n)jc[i]=jc[i-1]*i%mo;
	ny[n]=ksm(jc[n]);
	g(i,n,1)ny[i-1]=ny[i]*i%mo;
	f(i,1,n)ny[i]=ny[i]*jc[i-1]%mo;
	f(i,2,n){
		s=read();l=read();
		q[s].push_back(l);
		q[l].push_back(s);
	}
	dfs(1,0);m=0;
	f(i,2,n)m=(m+(mo+1-a[i]%mo)*c[i])%mo;
	write(m);putchar('\n');
	f(i,0,n)a[i]=b[i]=c[i]=G[i]=H[i]=0,q[i]={};
	f(i,0,n)f(j,0,n)f[i][j]=0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=read(),t=read();
	while(t--)doing();
	return 0;
}
