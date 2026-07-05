#include<algorithm>
#include<iostream>
#include<assert.h>
#include<cstring>
#include<cstdlib>
#include<vector>
#include<cstdio>
#include<bitset>
#include<queue>
#include<ctime>
#include<cmath>
#include<map>
#include<set>
#define infile(filename) freopen(filename".in","r",stdin)
#define outfile(filename) freopen(filename".out","w",stdout)
#define usefile(filename) infile(filename),outfile(filename)
using namespace std; typedef long long ll; typedef unsigned long long ull; typedef __int128 I;
inline char gc() { static const int BUF=1<<20; static char ch[BUF]={},*l=ch,*r=ch; return (l==r&&(r=(l=ch)+fread(ch,1,BUF,stdin),l==r))?EOF:*l++; }
template <typename T> void read(T &a) { static char ch,fushu; a=fushu=0; do ch=gc(); while(ch!='-'&&(ch<48||ch>57)); if(ch=='-') fushu=1,ch=gc(); do a=(a<<1)+(a<<3)+(ch^48),ch=gc(); while(ch>47&&ch<58); if(fushu) a=-a; return ; }
template <typename T,typename ...Args> void read(T &a,Args &...args) { read(a),read(args...); }
template <typename T> void ckmax(T &a,T b) { if(a<b) a=b; }
template <typename T> void ckmin(T &a,T b) { if(b<a) a=b; }
const int N=209,KK=3009,inf=1e8;
bool ST;
int TID,T,n,K,s[N]={};
namespace taskBF {
	int a[N]={};
	void solve() {
		int m,S,i,j,tot; bool has;
		for(m=n;m<=15;++m) {
			for(S=0;S<(1<<m);++S) {
				for(i=1;i<=m;++i) a[i]=S>>(i-1)&1;
				for(i=1,tot=has=0;i<=m;++i) {
					for(j=i;j<=m;++j) {
						if(a[j]!=s[j-i+1]) {
							if(a[j]<s[j-i+1])
								tot+=(m-j+1);
							break;
						}
						if(j-i+1==n) {
							has=true;
							break;
						} else ++tot;
					}
				}
				if(has&&tot==K) {
					for(i=1;i<=m;++i)
						printf("%d",a[i]);
					printf("\n");
					return ;
				}
			}
		}
		printf("Impossible\n");
		return ;
	}
}
namespace taskB {
	int f[KK][2]={},trans[KK]={}; pair<short,bool> from[KK][2]={};
	void solve() {
		int i,j,t,nt;
		for(i=1;i<=K;++i) f[i][0]=f[i][1]=inf; f[0][1]=inf;
		for(i=1;i<=K;++i) trans[i]=trans[i-1]+min(n-1,i);
		for(i=0;i<K;++i) for(t=0;t<2;++t) if(f[i][t]!=inf) {
			for(j=1;j<=K&&i+trans[j]<=K;++j)
				if(trans[j]&&f[i+trans[j]][t|(j>=n)]>f[i][t]+j+1) {
					f[i+trans[j]][t|(j>=n)]=f[i][t]+j+1;
					from[i+trans[j]][t|(j>=n)]=make_pair(i,t);
				}
		}
		if(f[K][1]==inf) printf("Impossible\n");
		else {
			vector<char> ans;
			for(i=K,t=1;i;) {
				if(i!=K) ans.push_back('1');
				for(j=1;j<f[i][t]-f[from[i][t].first][from[i][t].second];++j) ans.push_back('0');
				nt=from[i][t].second,i=from[i][t].first,t=nt;
			}
			reverse(ans.begin(),ans.end());
			for(auto v:ans) printf("%c",v); printf("\n");
		}
		return ;
	}
}
/*namespace taskShenMi {
	const int N=209,KK=2009,U=10;
	int pi[N]={},to[N][2]={},p[N]={},tp=0,isp[N]={};
	int f[KK][KK][U][2]={},in[N]={},exi[N][2]={},exj[N][2]={};
	struct note {
		short i,j,k; bool t,ls;
	} from[KK][KK][U][2];
	void solve() {
		int i,j,k,t,ii,ans=inf,ansi,ansj,ansk,anst,ansexl,ansexr;
		s[n+1]=-1;
		for(i=2;i<=n;++i) {
			j=pi[i-1];
			while(j&&s[j+1]!=s[i]) j=pi[j];
			if(s[j+1]==s[i]) ++j;
			pi[i]=j;
		}
		vector<int> a;
		for(i=0;i<=n;++i) {
			for(j=0;j<2;++j) {
				k=i;
				while(k&&s[k+1]!=j) k=pi[k];
				if(s[k+1]==j) ++k;
				to[i][j]=k;
				a.push_back(j);
				int len=a.size()-1;
				exi[i][j]=exj[i][j]=0;
				for(k=0;k<=len-to[i][j];++k) {
					for(ii=k;ii<=len;++ii) {
						if(a[ii]!=s[ii-k+1]) {
							if(a[ii]<s[ii-k+1]) {
								exi[i][j]+=len-k+1;
								++exj[i][j];
							}
							break;
						} else if(ii-k+1==n) {
							break;
						} else ++exi[i][j];
					}
				}
				a.pop_back();
			}
			in[i]=0;
			int len=int(a.size())-1;
			// printf("in[%d]: ",i); for(auto v:a) printf("%d ",v); printf("\n");
			for(j=0;j<=len;++j) {
				for(k=j;k<=len;++k) {
					if(a[k]!=s[k-j+1]) {
						if(a[k]<s[k-j+1]) {
							in[i]+=len-k+1;
						}
						break;
					} else if(k-j+1==n) {
						break;
					} else ++in[i];
				}
			}
			a.push_back(s[i+1]);
		}
		tp=0,memset(isp,false,(n+1)<<2);
		for(i=0;i<=n;++i) for(j=0;j<2;++j)
			if(s[i+1]!=j&&!isp[to[i][j]])
				isp[to[i][j]]=true,p[tp++]=to[i][j];
		sort(p,p+tp);
		p[tp]=n+1,isp[n+1]=true;
		// for(i=0;i<tp;++i) printf("%d ",p[i]); printf("(%d)\n",tp);
		for(i=0;i<=K;++i) for(j=0;j<=K;++j) for(k=0;k<tp;++k) f[i][j][k][0]=f[i][j][k][1]=inf;
		f[0][0][0][0]=0;
		auto contribute=[&](int ni,int nj,int nk,int nt,int nv,bool ls)->void {
			if(ni<=K&&f[ni][nj][nk][nt]>nv) {
				f[ni][nj][nk][nt]=nv;
				from[ni][nj][nk][nt]=(note){i,j,k,t,ls};
				if(ni+in[nk]==K&&nt) {
					if(nv<ans) {
						ans=nv;
						ansi=ni,ansj=nj,ansk=nk,anst=nt;
						ansexl=1,ansexr=0;
					}
				}
			}
			return ;
		};
		// printf("s: "); for(i=1;i<=n;++i) printf("%d ",s[i]); printf("\n");
		// for(i=0;i<=n;++i)  printf("[%d]: to0=(%d,%d,%d) to1=(%d,%d,%d) in=%d\n",i,to[i][0],exi[i][0],exj[i][0],to[i][1],exi[i][1],exj[i][1],in[i]);
		for(i=0;i<=K;++i) for(j=0;j<=K;++j) for(k=0;k<tp;++k) for(t=0;t<2;++t) if(f[i][j][k][t]!=inf&&f[i][j][k][t]<ans) {
			int ni=i,nj=j,nk=k,nt=t;
			for(ii=p[k];ii<=n&&ni+j*(ii-p[k]+1)<=K;++ii) {
				for(int ls=0;ls<2;++ls)
					if(s[i+1]==ls) {
						if(ni+in[ii+1]+j*(ii-p[k]+1)&&(nt|(ii+1==n))) {
							if(f[i][j][k][t]+(ii-p[k]+1)<ans) {
								ans=f[i][j][k][t]+(ii-p[k]+1);
								ansi=i,ansj=j,ansk=k,anst=nt,ansexl=p[k]+1,ansexr=ii+1;
							}
						}
					} else {
						contribute(ni+exi[ii][ls]+j*(ii-p[k]+1),nj+exj[ii][ls],to[k][ls],nt|(ii==n),f[i][j][k][t]+(ii-p[k]+1),ls);
					}
			}
		}
		// printf("ans=%d ansi=%d ansj=%d ansk=%d ansexl=%d ansexr=%d\n",ans,ansi,ansj,ansk,ansexl,ansexr);
		// for(i=0;i<=K;++i) { for(j=0;j<=K;++j) for(k=0;k<tp;++k) for(t=0;t<2;++t) if(f[i][j][k][t]!=inf) printf("f[%d,%d,%d,%d]=%d\n",i,j,k,t,f[i][j][k][t]); }
		// return ;
		if(ans==inf) return printf("Impossible\n"),void();
		vector<char> rey;
		for(i=ansexr;i>=ansexl;--i) rey.push_back(s[i]);
		f[0][0][0][0]=0;
		for(i=ansi,j=ansj,k=ansk,t=anst;f[i][j][k][t];) {
			note o=from[i][j][k][t];
			// printf("(%d,%d,%d,%d)=%d (%d,%d,%d,%d)=%d\n",i,j,k,t,f[i][j][k][t],o.i,o.j,o.k,o.t,f[o.i][o.j][o.k][o.t]);
			int delta=f[i][j][k][t]-f[o.i][o.j][o.k][o.t];
			rey.push_back(o.ls);
			for(ii=o.k+delta-1;ii>=o.k+1;--ii)
				rey.push_back(a[ii]);
			i=o.i,j=o.j,k=o.k,t=o.t;
		}
		reverse(rey.begin(),rey.end());
		for(auto v:rey) printf("%d",v); printf("\n");
		return ;
	}
}*/
namespace taskC {
	int f[KK][KK][2][2]={},tr1[KK]={};
	struct note {
		int i,j,t,u;
	} from[KK][KK][2][2];
	void solve() {
		note ansu; int ans=inf,i,j,t,u,ii;
		for(i=0;i<=K;++i) for(j=0;j<=K;++j) f[i][j][0][0]=f[i][j][0][1]=f[i][j][1][0]=f[i][j][1][1]=inf;
		for(i=1;i<=K&&i*(i+1)/2<=K;++i) f[i*(i+1)/2][i][0][0]=i;
		for(i=1;i<=K;++i) tr1[i]=tr1[i-1]+min(n-1,i);
		for(i=1;i<=K&&tr1[i]<=K;++i) f[tr1[i]][min(i,n-1)][1][i>=n]=i;
		for(i=0;i<=K;++i) for(j=0;j<=K;++j) for(t=0;t<2;++t) for(u=0;u<2;++u) if(f[i][j][t][u]!=inf) {
			if(i==K&&u) {
				if(ans>f[i][j][t][u])
					ans=f[i][j][t][u],ansu=(note){i,j,t,u};
			} else if(t==0) {
				for(ii=1;i+j*ii+tr1[ii]<=K&&(n>1||j>=1||ii<=3);++ii)
					if(f[i+j*ii+tr1[ii]][j+min(n-1,ii)][1][u|(ii>=n)]>f[i][j][t][u]+ii) {
						f[i+j*ii+tr1[ii]][j+min(n-1,ii)][1][u|(ii>=n)]=f[i][j][t][u]+ii;
						from[i+j*ii+tr1[ii]][j+min(n-1,ii)][1][u|(ii>=n)]=(note){i,j,t,u};
					}
			} else if(t==1) {
				for(ii=1;i+j*ii+ii*(ii+1)/2<=K;++ii)
					if(f[i+j*ii+ii*(ii+1)/2][j+ii][0][u]>f[i][j][t][u]+ii) {
						f[i+j*ii+ii*(ii+1)/2][j+ii][0][u]=f[i][j][t][u]+ii;
						from[i+j*ii+ii*(ii+1)/2][j+ii][0][u]=(note){i,j,t,u};
					}
			}
		}
		// for(i=0;i<=K;++i) for(j=0;j<=K;++j) for(t=0;t<2;++t) for(u=0;u<2;++u) if(f[i][j][t][u]!=inf)
		// 	printf("f[%d,%d,%d,%d]=%d (%d,%d,%d,%d)\n",i,j,t,u,f[i][j][t][u],from[i][j][t][u].i,from[i][j][t][u].j,from[i][j][t][u].t,from[i][j][t][u].u);
		if(ans==inf) printf("Impossible\n");
		else {
			vector<char> rey;
			i=ansu.i,j=ansu.j,t=ansu.t,u=ansu.u;
			f[0][0][0][0]=0;
			// printf("ans=%d ansu=(%d,%d,%d,%d)\n",ans,i,j,t,u);
			for(;i;) {
				note o=from[i][j][t][u];
				// printf("delta=%d-%d (%d,%d,%d,%d)\n",f[i][j][t][u],f[o.i][o.j][o.t][o.u],o.i,o.j,o.t,o.u);
				for(ii=f[i][j][t][u]-f[o.i][o.j][o.t][o.u];ii>0;--ii)
					rey.push_back(t);
				i=o.i,j=o.j,t=o.t,u=o.u;
			}
			for(ii=f[i][j][t][u];ii>0;--ii) rey.push_back(t);
			reverse(rey.begin(),rey.end());
			for(auto v:rey) printf("%d",v); printf("\n");
		}
	}
}
bool ED;
int main()
{
	usefile("string");
	int i; char ch;
	cerr<<"Use memory: "<<((&ST)-(&ED))/1048576.0<<"MiB"<<endl;
	read(TID,T);
	loop : --T;
	read(n,K);
	do ch=gc(); while(ch!='0'&&ch!='1');
	for(i=1;i<=n;++i) s[i]=ch=='1',ch=gc();
	if(TID<=3) {
		taskBF::solve();
	} else if(TID<=6) {
		taskB::solve();
	} else if(TID<=9) {
		taskC::solve();
	} else if(TID<=18) {
		// taskShenMi::solve();
		// Oh no!!!
	}
	if(T) goto loop;
	cerr<<"Use time: "<<(double)clock()/CLOCKS_PER_SEC*1000.0<<"ms"<<endl;
	return 0;
}