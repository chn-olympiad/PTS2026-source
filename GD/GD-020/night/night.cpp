#include<bits/stdc++.h>
using namespace std;bool Mbe;
namespace MAOJUN{

const int N=255;
int cid,n,m,a[N],b[N];

namespace SLV1{
	int c[N],d[N];
	inline bool slv(){
		for(int s=0;s<1<<n-m;s++){
			int p=n,q;
			for(int i=1;i<=p;i++)c[i]=a[i];
			for(int o=0;o<n-m;o++){
				q=0;
				if(s>>o&1){
					for(int i=3;i<=p;i++)d[++q]=c[i];
					d[++q]=c[1]^c[2];
				}else{
					d[++q]=c[p]^c[p-1];
					for(int i=1;i<=p-2;i++)d[++q]=c[i];
				}
				p=q;for(int i=1;i<=p;i++)c[i]=d[i];
			}
			bool ok=1;
			for(int i=1;i<=p;i++)ok&=c[i]==b[i];
			if(ok){
				puts("Yes");
				for(int i=0;i<n-m;i++)printf("%d ",s>>i&1?1:2);puts("");
				return 1;
			}
		}
		return 0;
	}
}
namespace SLV2{
	int c[N];
	inline bool slv(){
		if(m==1){
			puts("Yes");
			for(int i=1;i<n;i++)printf("1 ");puts("");
			return 1;
		}
		return 0;
	}
}
inline bool slv(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
	int A=0,B=0;
	for(int i=1;i<=n;i++)A^=a[i];
	for(int i=1;i<=m;i++)B^=b[i];
	if(A!=B)return 0;
	if(cid==1||cid==2)return SLV1::slv();
	if(cid==3)return SLV2::slv();
	return 0;
}
inline void main(){int T;scanf("%d%d",&cid,&T);while(T--)if(!slv())puts("No");}

}bool Med;int main(){
#ifdef IO
	freopen("C/night2.in","r",stdin);
	freopen(".out","w",stdout);
#endif
#ifdef TM
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#else
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
#endif
	MAOJUN::main();
	return 0;
}