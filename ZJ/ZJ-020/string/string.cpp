#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N=55,K=2005,M=20000005;
int c,t,n,k,tl,s1[N][2],s2[N][2],s3[N][2],nx[N],f[M],h[M];string s;
struct nd{int u,v,w,z;}a[M],g[M];
int cn;unordered_map<LL,int>mp;
inline int get(LL x){if(mp.count(x))return mp[x];mp[x]=++cn;return cn;}
inline int id(nd x){
    LL o=((x.u*K+x.v)*K+x.w)*2+x.z;
    return get(o);
}
void wt(int u,int v,int w,int z){
    if(f[id({u,v,w,z})]==1)return;nd o=g[id({u,v,w,z})];
    wt(o.u,o.v,o.w,o.z);printf("%d",h[id({u,v,w,z})]);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    for(cin>>c>>t;t--;){
        cin>>n>>k>>s;s=" "+s;
        for(int i=2,j=0;i<=n;++i){
            while(j&&s[j+1]!=s[i])j=nx[j];
            if(s[j+1]==s[i])++j;nx[i]=j;
        }
        for(int i=0;i<=n;++i)for(int j=0;j<2;++j){
            int u=i==n?nx[i]:i;s2[i][j]=s3[i][j]=0;
            while(u&&j!=s[u+1]-'0')u=nx[u];
            if(s[u+1]-'0'==j)++u;s1[i][j]=u;
            if(n!=1&&j<=s[1]-'0'||j<s[1]-'0')++s2[i][j];
            if(j<s[1]-'0')++s3[i][j];
            for(u=i;u;u=nx[u]){
                if(u<n&&s[u+1]-'0'>j||u<n-1&&s[u+1]-'0'>=j)++s2[i][j];
                if(u<n&&s[u+1]-'0'>j)++s3[i][j];
            }
            //printf("%d %d %d %d %d\n",i,j,s1[i][j],s2[i][j],s3[i][j]);
        }
        cn=0;mp.clear();a[tl=1]={0,0,0,0};f[id({0,0,0,0})]=1;int fl=0;
        for(int i=1;i<=tl;++i){
            int u=a[i].u,v=a[i].v,w=a[i].w,z=a[i].z;
            if(w==k&&z){wt(u,v,w,z);fl=1;break;}
            for(int j=0;j<2;++j){
                int U=s1[u][j],V=v+s3[u][j],W=w+s2[u][j]+v;int Z=z||U==n;
                if(V>k||W>k||(!Z&&(n-U)*V+w>k))continue;int o=id({U,V,W,Z});
                if(V<=k&&W<=k&&!f[o])f[o]=f[id({u,v,w,z})]+1,g[o]={u,v,w,z},h[o]=j,a[++tl]={U,V,W,Z};
            }
        }
        if(!fl)puts("Impossible");else puts("");
        for(int i=1;i<=cn;++i)f[i]=0;
    }
}