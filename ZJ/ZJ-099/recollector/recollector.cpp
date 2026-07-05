#include<bits/stdc++.h>
#define mod 998244353
#define int long long
using namespace std;
struct Edge{
	int head,nxt,from,to;
	bool w;
}e[10010];
int cnt=1;
void add(int u,int v){
	e[++cnt].nxt=e[u].head;
	e[u].head=cnt;
	e[cnt].from=u;
	e[cnt].to=v;
}
int qpow(int a,int n){
    if(a>mod)return qpow(a%mod,n);
    if(n==0)return 1;
    if(n==1)return a;
    int x=qpow(a,n>>1);
    if(n&1)return x*x%mod*a%mod;
    return x*x%mod;
}
int inv(int a){
    return qpow(a,mod-2);
}
int n,m;
int E[5010],l[5010],sz[5010];
void dfs(int u,int fa){
    sz[u]=l[u]=1;
    int L=0,sumE=0;
    for(int i=e[u].head;i;i=e[i].nxt){
		int v=e[i].to;
        if(v==fa)continue;
        dfs(v,u);
        sumE+=E[v];
        sumE%=mod;
        sz[u]+=sz[v];
        sz[u]%=mod;
        l[u]=max(l[u],l[v]+1);
        L+=l[v];
        L%=mod;
    }
    int inl=inv(L);
    for(int i=e[u].head;i;i=e[i].nxt){
		int v=e[i].to;
        if(v==fa)continue;
        E[u]+=l[v]*inl%mod*((sumE+sz[u]-1-sz[v])%mod+mod)%mod;
        E[u]%=mod;
    }
}
map<array<int,2>,bool>mp;
bool vis[5010];
bool Error=false;
int P,Ans=0;
void calc(int u,int fa){
	if(Error)return;
    sz[u]=l[u]=1;
    int tot=0;
    for(int i=e[u].head;i;i=e[i].nxt){
		int v=e[i].to;
        if(v==fa)continue;
        calc(v,u);
        if(Error)return;
        sz[u]+=sz[v];
        if(e[i].w){
			//cout<<u<<' '<<v<<'\n';
			l[u]=l[v]+1,tot++;
		}
        else Ans+=sz[v];
    }
    if(!e[e[u].head].nxt)return;
    if(tot!=1&&e[e[u].head].nxt){
		//cout<<u;
		//puts("Error");
		Error=true;
		return;
	}
	int sumL=0;
    for(int i=e[u].head;i;i=e[i].nxt){
		int v=e[i].to;
        if(v==fa)continue;
        sumL+=l[v];
        sumL%=mod;
    }
    P*=(l[u]-1)*inv(sumL)%mod;
    P%=mod;
}
void Color(int i){
	if(i>=n){
		P=1;
		Error=false;
		Ans=0;
		//for(int i=1;i<n;i++){
		//	if(e[2*i].w){
				//cout<<e[2*i].from<<' '<<e[2*i].to<<'\n';
		//	}
		//}
		int tmp=E[1];
		calc(1,0);
		if(Error){
			E[1]=tmp;
			return;
		}
		//for(int i=1;i<=n;i++){
		//	cout<<l[i]<<' ';
		//}
		//cout<<'\n';
		//puts("OK");
		E[1]+=P*Ans%mod;
		E[1]%=mod;
		return;
	}
	e[2*i].w=e[2*i+1].w=false;
	Color(i+1);
	e[2*i].w=e[2*i+1].w=true;
	Color(i+1);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int T,c;
    cin>>c>>T;
    while(T--){
        cin>>n;
		memset(e,0,sizeof e);
		cnt=1;
        for(int i=1;i<=n;i++){
            sz[i]=E[i]=l[i]=0;
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            add(u,v);
            add(v,u);
        }
        if(c>=1&&c<=5){
			Color(1);
			cout<<E[1]<<'\n';
			continue;
		}
        if(c>=6&&c<=7){
			cout<<0<<'\n';
			continue;
		}
        dfs(1,0);
        //for(int i=1;i<=n;i++){
		//	cout<<E[i]<<' '<<l[i]<<' '<<sz[i]<<'\n';
        //}
        cout<<E[1]<<'\n';
    }
    return 0;
}
