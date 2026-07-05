#include<iostream>
#include<vector>
#include<algorithm>

//err
using i64=long long;

constexpr int mod=998244353;

constexpr int MAXN=5e3+9;//t<=5

int fastpow(int x,int exp){
    int ret=1;
    for(;exp;exp>>=1){
        if(exp&1) ret=(i64)ret*x%mod;
        x=(i64)x*x%mod;
    }
    return ret;
}
int rev(int x){return fastpow(x,mod-2);}

std::vector<int> E[MAXN];
int fa[MAXN],siz[MAXN];
int Pl[MAXN][MAXN];

int Ps[MAXN][MAXN];
int nPs[MAXN];
int ans=0;
void dfs(int u)
{
	siz[u]=1;
	if(E[u].size()==1&&E[u][0]==fa[u]){
		Pl[u][1]=1;
//		for(int i=0;i<=siz[u];i++)
//			printf("%d ",Pl[u][i]);
//		printf(" Node#%dPl\n",u);
		return;
	}
	Ps[u][0]=1;
	
	for(auto v:E[u])
	{
		if(v==fa[u]) continue;
		fa[v]=u;
		dfs(v);
		
		for(int i=0;i<=siz[u]+siz[v];i++)
			nPs[i]=0;
		for(int j=1;j<=siz[v];j++)
			for(int i=0;i<=siz[u];i++)
				nPs[i+j]=(nPs[i+j]+(i64)Ps[u][i]*Pl[v][j])%mod;
		siz[u]+=siz[v];
		for(int i=0;i<=siz[u];i++)
			Ps[u][i]=nPs[i];
	}
	int Erevs=0;
	for(int i=1;i<=siz[u];i++)
		Erevs=(Erevs+(i64)Ps[u][i]*rev(i))%mod;
		
//	for(int i=0;i<=siz[u];i++)
//		printf("%d ",Ps[u][i]);
//	printf(" Node#%dPs\n",u);
		
	for(int i=1;i<=siz[u];i++)
		Pl[u][i]=0;
		
	for(auto v:E[u])
	{
		if(v==fa[u]) continue;		
			
		i64 tmp=0,Elv=0;
		for(int j=siz[v];j;j--)
			tmp+=Pl[v][j],Elv+=tmp;
		Elv%=mod;
		int Pslv=(i64)Erevs*Elv%mod;
		
//		printf("u=%d v=%d,Erevs=%d Elv=%lld Pslv=%d\n",u,v,Erevs,Elv,Pslv);
		
		ans=(ans+i64(mod+1-Pslv)*siz[v])%mod;
		for(int i=1;i<=siz[v];i++)
			Pl[u][i+1]=(Pl[u][i+1]+(i64)Pslv*Pl[v][i])%mod;
	}
	
//	for(int i=0;i<=siz[u];i++)
//		printf("%d ",Pl[u][i]);
//	printf(" Node#%dPl\n",u);
}


void slove(int c)
{
	int N;std::cin>>N;
    
    for(int i=1;i<=N;i++)
        E[i].clear();
    for(int i=1;i<N;i++){
        int u,v;std::cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }
    ans=0;
    dfs(1);
    printf("%d\n",ans);
}

int main()
{
    std::cin.sync_with_stdio(false);
    std::cin.tie(nullptr);

    int c,t;std::cin>>c>>t;
    while(t--) slove(c);

    return 0;
}

//#include<cstring>
//
//#include<iostream>
//#include<vector>
//
//
//using i64=long long;
//
//constexpr int mod=998244353;
//
//constexpr int MAXN=5e3+9;//t<=5
//
//std::vector<int> E[MAXN];
//
//int fa[MAXN],siz[MAXN];
//int P[MAXN][MAXN];//p(l_i)
//int psgl[MAXN];//S p[sigml=i]
//int tmp[MAXN];
//int Psl[MAXN];
//
//int fastpow(int x,int exp){
//    int ret=1;
//    for(;exp;exp>>=1){
//        if(exp&1) ret=(i64)ret*x%mod;
//        x=(i64)x*x%mod;
//    }
//    return ret;
//}
//int rev(int x){return fastpow(x,mod-2);}
//
//int ans;
//void dfs(int u)
//{
//    siz[u]=1;
//    if(E[u].size()==1&&u!=1){
//        P[u][1]=1;
//        return;
//    }
//    psgl[0]=1;
//
//    for(auto v:E[u])
//    {
//        if(v==fa[u]) continue;
//        fa[v]=u;
//        dfs(v);
//
//        siz[u]+=siz[v];
//        for(int i=1;i<=siz[u];i++)
//            tmp[i]=0;
//        for(int i=siz[u];i;i--)
//            for(int j=1;j<=siz[j];j++)
//                tmp[i]=(tmp[i]+
//                    (i64)psgl[i-j]*P[v][j]
//                )%mod;
//        for(int i=0;i<=siz[u];i++)
//            psgl[i]=tmp[i];
//    }
//    
//    for(auto v:E[u])//N^2
//	{
//		if(v==fa[u]) continue;
//		Psl[v]=0;
//		for(int j=1;j<=siz[v];j++)
//			for(int i=j+1;i<=siz[u];i++)
//				Psl[v]=(Psl[v]+(i64)P[v][j]*psgl[i]%mod*j%mod*rev(i))%mod;
//		for(int j=1;j<=siz[v];j++)
//			P[u][j+1]=(P[u][j+1]+(i64)P[v][j]*Psl[v])%mod;
//		ans=(ans+(i64)(mod+1-Psl[v])*siz[v])%mod;
//	}
//}
//
//void slove(int c)
//{
//    int N;std::cin>>N;
//    
//    for(int i=1;i<=N;i++)
//        E[i].clear();
//    for(int i=1;i<N;i++){
//        int u,v;std::cin>>u>>v;
//        E[u].push_back(v);
//        E[v].push_back(u);
//    }
//    memset(fa+1,0x00,N*sizeof(int));
//    ans=0;
//    dfs(1);
//    printf("%d\n",ans);
//}
//
//int main()
//{
//    std::cin.sync_with_stdio(false);
//    std::cin.tie(nullptr);
//
//    int c,t;std::cin>>c>>t;
//    while(t--) slove(c);
//
//    return 0;
//}
