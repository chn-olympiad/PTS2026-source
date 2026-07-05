#include<bits/stdc++.h>
using namespace std;bool Mbe;
namespace MAOJUN{

typedef long long ll;
const int N=205,K=3005;
int n,k;char s[N],t[K*2];
int cid,m;
inline void chk(){
	bool ok=0;
	for(int l=1;l<=m;l++)for(int r=l;r<=m;r++){
		string S,T;
		for(int i=1;i<=n;i++)S+=s[i];
		for(int i=l;i<=r;i++)T+=t[i];
		k-=T<S;ok|=S==T;
	}
	assert(ok&&!k);
}

namespace SLV1{
	const int K=2005;
	int w[K*2],f[K*2][K];
	inline void slv(){
		for(int i=1;i<=k*2||i<=n;i++)w[i]=w[i-1]+min(n-1,i);
		if(n==1&&k||k<w[n]){puts("Impossible");return;}
		memset(f,0xff,sizeof f);
		for(int i=n;w[i]<=k;i++)f[i][w[i]]=0;
		for(int i=1;i<=k*2;i++)for(int j=0;j<=k;j++)if(~f[i][j]){
			if(j==k){
				m=i;
				while(1){
					if(!f[i][j]){
						for(int o=1;o<=i;o++)t[o]='0';
						break;
					}
					int x=f[i][j];i-=x+1;j-=w[x];
					t[i+1]='1';
					for(int o=1;o<=x;o++)t[i+1+o]='0';
				}
				for(int i=1;i<=m;i++)putchar(t[i]);puts("");
#ifdef TM
				chk();
#endif
				return;
			}
			for(int x=1;j+w[x]<=k;x++)f[i+1+x][j+w[x]]=x;
		}
#ifdef TM
		assert(0);
#endif
		puts("Impossible");
	}
}
const int Z=2e7+5,P=1e7+7;
int hd[P];ll ky[Z];int ns[Z];
int dx,pr[Z],tz[Z],tj[Z],tl[Z],tr[Z],tp[Z],qr,qq[Z];bool vl[Z],tc[Z],tk[Z];
inline bool ins(int z,int j,int l,int r,int p,bool c,bool ok){
	if(z>k*2+5)return 0;//???
	if(j>k)return 0;
	ll H=((ll)z*K*N*N+(ll)j*N*N+l*N+r)*2+ok;
	int tt=H%P;
	for(int i=hd[tt];i;i=ns[i])if(ky[i]==H)return 0;
	dx++;if(dx>=Z)return 0;
	ns[dx]=hd[tt];hd[tt]=dx;ky[dx]=H;
	pr[dx]=p;vl[dx]=c;
	tz[dx]=z;tj[dx]=j;tl[dx]=l;tr[dx]=r;tp[dx]=p;tc[dx]=c;tk[dx]=ok;
	if(j==k&&ok){
		m=0;
		for(;pr[dx];dx=pr[dx]){
			putchar(t[++m]=0x30|vl[dx]);
		}puts("");
#ifdef TM
		chk();
#endif
		return 1;
	}
	qq[++qr]=dx;return 0;
}
int Tl[N][N][2],Tr[N][N][2],Tw[N][N][2];bool Tk[N][N][2];
inline void slv(){
	scanf("%d%d%s",&n,&k,s+1);
	if(n==1&&k==0){printf("%c\n",s[1]);return;}
	if(4<=cid&&cid<=6)return SLV1::slv();
	for(int l=1;l<=n;l++)for(int r=l-1;r<=n;r++)for(int o:{0,1}){
		int m=r-l+2;t[1]=0x30|o;
		for(int i=l;i<=r;i++)t[i-l+2]=s[i];
		int Mx=0,p=0;
		for(int i=1;i<=n;i++){
			int j=0;
			while(i+j<=n&&j<m&&s[i+j]==t[1+j])j++;
			if(j>Mx){Mx=j;p=i;}
		}
		int tl=1,tr=0,w=0;
		if(Mx){
			tl=p;tr=p+Mx-1;
			int lc=0;
			while(tl+lc<=tr&&s[tl+lc]==s[1+lc])lc++;
			if(lc!=n&&s[lc+1]=='1')w=-1;
			else w=min(lc,n-1);
		}else if(s[1]=='1')w=-1;
		Tl[l][r][o]=tl;Tr[l][r][o]=tr;Tw[l][r][o]=w;Tk[l][r][o]=Mx==n;
	}
	memset(hd,0,sizeof hd);dx=qr=0;
	ins(0,0,1,0,0,0,0);
	for(int ql=1;ql<=qr;ql++){
		int q=qq[ql];
		int z=tz[q],j=tj[q],l=tl[q],r=tr[q],c=tc[q],ok=tk[q];
		for(int o:{0,1}){int w=Tw[l][r][o];
			if(ins(z+1,j+(w==-1?z+1:w),Tl[l][r][o],Tr[l][r][o],q,o,ok||Tk[l][r][o]))return;
		}
	}
	puts("Impossible");
}
inline void main(){int T;scanf("%d%d",&cid,&T);while(T--)slv();}

}bool Med;int main(){
#ifdef IO
	freopen("B/string1.in","r",stdin);
	freopen(".out","w",stdout);
#endif
#ifdef TM
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#else
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
#endif
	MAOJUN::main();
	return 0;
}