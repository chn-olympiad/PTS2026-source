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
const int N=205,M=3005,S=7.7e8,V=30000;
int o[M],O[M*2],E;short P[S],*f[N][2][M];
int a[N],c[N],u[N][2],v[N][2],w[N][2];char e[N*M*2];
struct op{int x,t,k,d;}p,q;queue<op>Q;
inline void ycl(){
	int n=200,m=3000,s=0,l=0;
	f(i,1,m)O[i]=M*M;
	f(i,0,m)f(j,0,n)O[i+j]=min(O[i+j],O[i]+i+j);
	f(i,1,m)assert(O[i-1]<=O[i]);
	f(k,0,m){
		if(O[l+1]<=k)++l;o[k]=l;
		f(x,0,n-1)f(t,0,1)f[x][t][k]=P+s,s+=l+1;
	}E=s;
	cerr<<(sizeof(P)*1.0+sizeof(o)*3+sizeof(a)*11+sizeof(e)+sizeof(f)*10)/1024/1024<<" "<<s<<" "<<S<<endl;
}
inline void doing(){
	n=read();m=read();l=0;
	scanf("%s",e+1);
	f(i,1,n)a[i]=e[i]^48;
	f(i,2,n){
		while(l&&a[i]!=a[l+1])l=c[l];
		c[i]=l+=(a[i]==a[l+1]);
	}
	f(i,1,n){
		f(x,0,1){
			int z,p=0,q=0;
			for(z=i-1;z;z=c[z])if(x==a[z+1]&&z+1<n)++p;if(x==a[z+1]&&z+1<n)++p;
			for(z=i-1;z;z=c[z])if(x<a[z+1]        )++q;if(x<a[z+1]        )++q;
			for(z=i-1;z&&x!=a[z+1];z=c[z]);
			z+=(x==a[z+1]);
			u[i-1][x]=z;v[i-1][x]=p;w[i-1][x]=q;
		}
	}
	if(1){/////////////////////////////////////////////////////////////////////////////////////////
//		a[0]=c[0]=-1;
//		f(i,1,n)printf("(   %2lld   ) ",a[i]);
//		cout<<endl;
//		f(i,1,n)printf("(   %2lld   ) ",c[i]);
//		cout<<endl;
//		f(i,0,n-1)printf("(%2lld,%2lld,%2lld) ",u[i][0],v[i][0],w[i][0]);
//		cout<<endl;
//		f(i,0,n-1)printf("(%2lld,%2lld,%2lld) ",u[i][1],v[i][1],w[i][1]);
//		cout<<endl<<endl;
	}//////////////////////////////////////////////////////////////////////////////////////////////
	f(i,0,E)P[i]=0;f[0][0][0][0]=-V;
	for(Q.push({});Q.size();Q.pop()){
		p=Q.front();int dx=f[p.x][p.t][p.k][p.d];
		f(_,0,1){
			int U=u[p.x][_],V=v[p.x][_],W=w[p.x][_];
			q={U,p.t,p.k+V+p.d+W,p.d+W};
			if(q.x==n)q.x=c[q.x],q.t=1;
			short&dy=f[q.x][q.t][q.k][q.d];
			if(q.k<=m&&!dy){dy=dx+1;if(!q.d)Q.push(q);}
		}
	}
	p={s=0};
	f(k,0,m)f(x,0,n-1)f(t,0,1){
		int r=o[k];short dx,*F=f[x][t][k];
		if(x>k)continue;
//		if(x>k)f(d,0,r)assert(!f[x][t][k][d]);//
		f(d,0,r)if(dx=F[d]){
			++dx;
			f(_,0,1){
				int U=u[x][_],V=v[x][_],W=w[x][_],T=U==n;
				if(T)U=c[U];
				if(k+V+d+W<=m){
					short&dy=f[U][t||T][k+V+d+W][d+W];
					dy=min(dy,dx);
				}
			}
		}
		if(t&&k==m)f(d,0,r)if(F[d]<s)s=F[d],p={x,t,k,d};
	}
//	cout<<f[0][0][0][0]+V<<" "<<f[0][1][0][0]+V<<" "<<f[0][0][1][1]+V<<"????????\n";
//	cout<<"---\n";
//	cout<<n<<" "<<m<<endl;
//	f(i,1,n)cout<<e[i];cout<<endl;
//	cout<<s+V<<" | "<<p.x<<" "<<p.t<<" "<<p.k<<" "<<p.d<<endl;
	//
//	string QWQ="000000000000000000000000000000000000000000000001111111100000000";
//	p={};
//	for(char eee:QWQ){
//		int dx=f[p.x][p.t][p.k][p.d];
//		int _=eee^48;
//		int U=u[p.x][_],V=v[p.x][_],W=w[p.x][_];
//		q={U,p.t,p.k+V+p.d+W,p.d+W};
//		if(q.x==n)q.x=c[q.x],q.t=1;
//		short&dy=f[q.x][q.t][q.k][q.d];
//		cout<<p.x<<" "<<p.t<<" "<<p.k<<" "<<p.d<<" | "<<q.x<<" "<<q.t<<" "<<q.k<<" "<<q.d<<" | "<<dx<<"->>"<<dy<<endl;
//		p=q;
//		if(!(0<=q.x&&q.x<n&&0<=q.k&&q.k<=m&&q.d<=o[q.k])){
//			cout<<q.k<<" "<<q.d<<" | "<<O[q.d]<<" - "<<o[q.k]<<endl;
//			exit(-1);
//		}
//	}
//	exit(0);
	//
	if(!s){printf("Impossible\n");return;}
	for(l=0;p.x||p.t||p.k||p.d;p=q){
		f(x,0,n-1)f(t,0,1)f(_,0,1){
			int U=u[x][_],V=v[x][_],W=w[x][_],T=U==n;
			if(T)U=c[U];
			if(U!=p.x||(t||T)!=p.t)continue;
			q={x,t,p.k-p.d-V,p.d-W};
			if(0>q.k||q.k>m||0>q.d||q.d>o[q.k])continue;
			if(f[q.x][q.t][q.k][q.d]+1==s){--s;e[++l]=_;goto ed;}
		}
		ed:;
	}
	g(i,l,1)putchar(e[i]^48);putchar('\n');
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),t=read();ycl();
	while(t--)doing();
}
