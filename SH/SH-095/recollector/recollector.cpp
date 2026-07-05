#include<algorithm>
#include<cstring>
#include<cstdio>
#include<vector>
using namespace std;
const int P=998244353;
inline void add(int &a,int b){
	((a+=b)>=P)&&(a-=P);	return;
}
inline int qpow(int a,int b){
	int c=1;
	for(;b;a=1ll*a*a%P,b>>=1)
		(b&1)&&(c=1ll*c*a%P);
	return c;
}
const int N=5010,M=N+N;
int C,_,n,idx,res;	int h[N],e[M],ne[M];
int sz[N],son[N],mxdep[N],f[N][N],g[N];
inline void dfs1(int u,int fa){
	int &su=(sz[u]=1),&du=(mxdep[u]=1),&snu=(son[u]=0);
	for(int i=h[u],v;~i;i=ne[i]){
		if((v=e[i])==fa)
			continue;
		dfs1(v,u);	su+=sz[v];
		du=max(du,mxdep[v]+1);
		(mxdep[snu]<mxdep[v])&&(snu=v);
	}
	return;
}
bool st[N][N],stp[N][N],sts[N][N],curb[N];
int pre[N][N],pres[N],suf[N][N],sufs[N],curp[N];
inline void dfs3(int u,int fa){
	// fprintf(stderr,"dfs3(%d,%d):?\n",u,fa);fflush(stderr);
	vector<int> sons{0};
	for(int i=h[u],v;~i;i=ne[i]){
		if((v=e[i])==fa)
			continue;
		sons.emplace_back(v);
		dfs3(v,u);
	}
	if(sons.size()==1){
		st[u][0]=false;	st[u][1]=true;
		f[u][1]=1;	return;
	}
	if(sons.size()==2){
		memcpy(f[u]+1,f[sons[1]],mxdep[u]<<2);
		memcpy(st[u]+1,st[sons[1]],mxdep[u]);
		return;
	}
	// fputs("OK0",stderr);fflush(stderr);
	int tots=sons.size()-1;
	pres[1]=mxdep[sons[1]];
	memcpy(pre[1]+1,f[sons[1]]+1,pres[1]<<2);
	memcpy(stp[1]+1,st[sons[1]]+1,pres[1]);
	for(int i=2,sm=pres[1];i<=tots;i++){
		int v=sons[i],lv=mxdep[v];
		memset(pre[i]+1,0,(sm+lv)<<2);
		memset(stp[i]+1,false,sm+lv);
		for(int len=1;len<=lv;len++){
			if(!st[v][len])
				continue;
			for(int j=1;j<=sm;j++){
				if(!stp[i-1][j])
					continue;
				stp[i][j+len]=true;
				add(pre[i][j+len],1ll*pre[i-1][j]*f[v][len]%P);
			}
		}
		pres[i]=(sm+=lv);
		int sum=0;
		for(int j=1;j<=sm;j++)
			if(stp[i][j])
				add(sum,pre[i][j]);
		sum=qpow(sum,P-2);
		for(int j=1;j<=sm;j++)
			if(stp[i][j])
				pre[i][j]=1ll*pre[i][j]*sum%P;
	}
	// fputs("OK1",stderr);fflush(stderr);
	sufs[tots]=mxdep[sons[tots]];
	memcpy(suf[tots]+1,f[sons[tots]]+1,sufs[tots]<<2);
	memcpy(sts[tots]+1,st[sons[tots]]+1,sufs[tots]);
	for(int i=tots-1,sm=sufs[tots];i;i--){
		int v=sons[i],lv=mxdep[v];
		memset(suf[i]+1,0,(sm+lv)<<2);
		memset(sts[i]+1,false,sm+lv);
		for(int len=1;len<=lv;len++){
			if(!st[v][len])
				continue;
			for(int j=1;j<=sm;j++){
				if(!sts[i+1][j])
					continue;
				sts[i][j+len]=true;
				add(suf[i][j+len],1ll*suf[i+1][j]*f[v][len]%P);
			}
		}
		// fprintf(stderr,"sm=%d\n",sm);
		sufs[i]=(sm+=lv);
		int sum=0;
		for(int j=1;j<=sm;j++)
			if(sts[i][j])
				add(sum,suf[i][j]);
		sum=qpow(sum,P-2);
		for(int j=1;j<=sm;j++)
			if(sts[i][j])
				suf[i][j]=1ll*suf[i][j]*sum%P;
		/*sum=0;
		for(int j=1;j<=sm;j++)
			if(sts[i][j])
				add(sum,suf[i][j]);*/
	}
	// fputs("OK2",stderr);fflush(stderr);
	/*for(int i=1;i<=tots;i++){
		fprintf(stderr,"pre[%d]: ",i);
		for(int j=1;j<=pres[i];j++)
			fprintf(stderr,"%d ",pre[i][j]);
		fprintf(stderr,"\n");
		fprintf(stderr,"stp[%d]: ",i);
		for(int j=1;j<=pres[i];j++)
			fprintf(stderr,"%d ",stp[i][j]);
		fprintf(stderr,"\n");
	}
	for(int i=tots;i;i--){
		fprintf(stderr,"suf[%d]: ",i);
		for(int j=1;j<=sufs[i];j++)
			fprintf(stderr,"%d ",suf[i][j]);
		fprintf(stderr,"\n");
		fprintf(stderr,"sts[%d]: ",i);
		for(int j=1;j<=sufs[i];j++)
			fprintf(stderr,"%d ",sts[i][j]);
		fprintf(stderr,"\n");
	}*/
	// fprintf(stderr,"u=%d\n",u);
	memset(f[u]+1,0,mxdep[u]<<2);
	memset(st[u]+1,false,mxdep[u]);
	for(int i=1;i<=tots;i++){
		int v=sons[i],lv=mxdep[v];
		for(int lenv=1,val;lenv<=lv;lenv++){
			if(!st[v][lenv])
				continue;
			int sm;
			if(i==1){
				memcpy(curp+1,suf[i+1]+1,sufs[i+1]<<2);
				memcpy(curb+1,sts[i+1]+1,sm=sufs[i+1]);
			}
			else if(i==tots){
				memcpy(curp+1,pre[i-1]+1,pres[i-1]<<2);
				memcpy(curb+1,stp[i-1]+1,sm=pres[i-1]);
			}
			else{
				for(int a=1;a<=pres[i-1];a++){
					if(!stp[i-1][a])
						continue;
					for(int b=1;b<=sufs[i+1];b++){
						if(!sts[i+1][b])
							continue;
						curb[a+b]=true;
						add(curp[a+b],1ll*pre[i-1][a]*suf[i+1][b]%P);
					}
				}
				sm=pres[i-1]+sufs[i+1];
				int sum=0;
				for(int j=1;j<=sm;j++)
					if(curb[j])
						add(sum,curp[j]);
				sum=qpow(sum,P-2);
				for(int j=1;j<=sm;j++)
					if(curb[j])
						curp[j]=1ll*curp[j]*sum%P;
			}
			/*fprintf(stderr,"i=%d,v=%d,lenv=%d\n",i,v,lenv);
			fprintf(stderr,"sm=%d: ",sm);
			for(int j=1;j<=sm;j++)
				fprintf(stderr,"%d ",curp[j]);
			fprintf(stderr,"\n");
			fprintf(stderr,"sm=%d: ",sm);
			for(int j=1;j<=sm;j++)
				fprintf(stderr,"%d ",curb[j]);
			fprintf(stderr,"\n");*/
			int curprob=0;
			for(int sum=1;sum<=sm;sum++){
				if(!curb[sum])
					continue;
				curprob=(curprob+1ll*sum*qpow(sum+lenv,P-2)%P*curp[sum])%P;
			}
			// fprintf(stderr,"f[v][lenv]=%d\n",f[v][lenv]);
			int pprob=1ll*curprob*f[v][lenv]%P;
			// fprintf(stderr,"prob=%d\n",pprob);
			// fprintf(stderr,"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!: prob=%d, sz[%d]=%d, res=%d\n",pprob,v,sz[v],1ll*pprob*sz[v]%P);
			res=(res+1ll*pprob*sz[v])%P;
			st[u][lenv+1]=true;
			add(f[u][lenv+1],1ll*(P+1-curprob)*f[v][lenv]%P);
		}
	}
	int sum=0;
	for(int j=1;j<=mxdep[u];j++)
		if(st[u][j])
			add(sum,f[u][j]);
	sum=qpow(sum,P-2);
	for(int j=1;j<=mxdep[u];j++)
		if(st[u][j])
			f[u][j]=1ll*f[u][j]*sum%P;
	/*fprintf(stderr,"u=%d: ",u);
	for(int i=1;i<=n;i++)
		fprintf(stderr,"%d ",f[u][i]);
	fputs("\n",stderr);
	fprintf(stderr,"u=%d: ",u);
	for(int i=1;i<=n;i++)
		fprintf(stderr,"%d ",st[u][i]);
	fputs("\n",stderr);*/
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(scanf("%d%d",&C,&_);_--;){
		scanf("%d",&n);	idx=0;
		memset(h+1,-1,n<<2);
		for(int i=1,a,b;i<n;i++){
			scanf("%d%d",&a,&b);
			e[idx]=b;	ne[idx]=h[a];	h[a]=idx++;
			e[idx]=a;	ne[idx]=h[b];	h[b]=idx++;
		}
		for(int i=1;i<=n;i++)
			memset(f[i]+1,0,n<<2);
		res=0;
		dfs1(1,0);	dfs3(1,0);
		/*for(int u=1;u<=n;u++){
			fprintf(stderr,"u=%d: ",u);
			for(int i=1;i<=n;i++)
				fprintf(stderr,"%d ",f[u][i]);
			fputs("\n",stderr);
			fprintf(stderr,"u=%d: ",u);
			for(int i=1;i<=n;i++)
				fprintf(stderr,"%d ",st[u][i]);
			fputs("\n",stderr);
		}*/
		printf("%d\n",res);
		idx=0;	res=0;	memset(h+1,-1,n<<2);
		memset(sz+1,0,n<<2);	memset(son+1,0,n<<2);
		memset(mxdep+1,0,n<<2);
		for(int i=1;i<=n;i++)
			memset(f[i]+1,0,n<<2);
		memset(g+1,0,n<<2);
		for(int i=1;i<=n;i++){
			memset(st[i]+1,0,n);
			memset(stp[i]+1,0,n);
			memset(sts[i]+1,0,n);
		}
		memset(curb+1,0,n);
		for(int i=1;i<=n;i++){
			memset(pre[i]+1,0,n<<2);
			memset(suf[i]+1,0,n<<2);
		}
		memset(pres+1,0,n<<2);
		memset(sufs+1,0,n<<2);
		memset(curp+1,0,n<<2);
		// fprintf(stderr,"-----------------------------------\n");
	}
	return 0;
}