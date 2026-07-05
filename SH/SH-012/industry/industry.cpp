#include <bits/stdc++.h>
using namespace std;
inline long long read(){
    long long c=1,f=0;char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-'){
            c=-1;
        }
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        f=f*10+ch-'0';ch=getchar();
    }
    return c*f;
}
inline void write(long long x){
    if(x<0){
        putchar('-');write(-1*x);return;
    }
    if(x>=10){
        write(x/10);
    }
    putchar('0'+x%10);return;
}
const long long N=100105;
long long c,n,m,h[N],w[N*2],ne[N*2],tot,fa[N][20],dep[N],dfn[N],ed[N],cnt,rt,ans,deg[N];
void dfs(long long u,long long pre){
    fa[u][0]=pre;dep[u]=dep[pre]+1;dfn[u]=++cnt;
    for(int i=1;i<20;i++){
        fa[u][i]=fa[fa[u][i-1]][i-1];
    }
    for(int i=h[u];i;i=ne[i]){
        if(w[i]==pre){
            continue;
        }
        dfs(w[i],u);
    }
    ed[u]=cnt;return;
}
long long querylca(long long x,long long y){
    if(dep[x]<dep[y]){
        swap(x,y);
    }
    for(int i=19;i>=0;i--){
        if(dep[fa[x][i]]>=dep[y]){
            x=fa[x][i];
        }
    }
    if(x==y){
        return x;
    }
    for(int i=19;i>=0;i--){
        if(fa[x][i]!=fa[y][i]){
            x=fa[x][i];y=fa[y][i];
        }
    }
    return fa[x][0];
}
long long querydis(long long x,long long y){
    return dep[x]+dep[y]-dep[querylca(x,y)]*2;
}
long long calc1(long long x,long long y,long long z){
    long long ret=0;
    if(x==rt){
        if(y==rt){
            ret=1;
        }
        else{
            ret=2;
        }
    }
    else{
        if(x==y){
            ret=1;
        }
        else{
            if(y==rt){
                ret=2;
            }
            else{
                ret=3;
            }
        }
    }
    if(ret<=z){
        return 1;
    }
    return 0;
}
long long calc2(long long s,long long t,long long tp,long long y){
    if(ne[h[y]]!=0){
        return 0;
    }
    if(tp==1){
        return querydis(s,t);
    }
    if(s==y){
        return 0;
    }
    return 1;
}
long long calc3(long long x,long long y){
    if(x==y){
        if(n==2){
            return 1;
        }
        return 0;
    }
    if(ne[h[y]]==0){
        return 1;
    }
    if(ne[ne[h[y]]]!=0){
        return 0;
    }
    for(int i=h[y];i;i=ne[i]){
        if(ne[h[w[i]]]==0&&x!=w[i]){
            return 1;
        }
    }
    return 0;
}
inline void add(long long x,long long y){
    w[++tot]=y;
    ne[tot]=h[x];
    h[x]=tot;
    return;
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read();n=read();
    for(int i=1;i<n;i++){
        long long x=read(),y=read();add(x,y);add(y,x);deg[x]++;deg[y]++;
    }
    m=read();
    dfs(1,0);
    if(c==1){
        for(int i=1;i<=n;i++){
            if(deg[i]==n-1){
                rt=i;
            }
        }
        for(int i=1;i<=m;i++){
            long long s=read(),t=read(),tp1=read(),tp2=read(),d=read();ans=0;
            if(tp1==0&&tp2==0){
                ans+=calc1(s,t,d);
            }
            if(tp1==0&&tp2==1){
                if(s==t){
                    ans+=calc1(s,t,d);
                }
                else{
                    if(s==rt||t==rt){
                        ans+=calc1(s,s,d);ans+=calc1(s,t,d);
                    }
                    else{
                        ans+=calc1(s,s,d);ans+=calc1(s,rt,d);ans+=calc1(s,t,d);
                    }
                }
            }
            if(tp1==1&&tp2==0){
                if(s==t){
                    ans+=calc1(s,t,d);
                }
                else{
                    if(s==rt||t==rt){
                        ans+=calc1(s,t,d);ans+=calc1(t,t,d);
                    }
                    else{
                        ans+=calc1(s,t,d);ans+=calc1(rt,t,d);ans+=calc1(t,t,d);
                    }
                }
            }
            if(tp1==1&&tp2==1){
                if(s==t){
                    ans+=calc1(s,t,d);
                }
                else{
                    if(s==rt||t==rt){
                        ans+=calc1(s,s,d);ans+=calc1(s,t,d);ans+=calc1(t,s,d);ans+=calc1(t,t,d);
                    }
                    else{
                        ans+=calc1(s,s,d);ans+=calc1(s,rt,d);ans+=calc1(s,t,d);
                        ans+=calc1(rt,s,d);ans+=calc1(rt,rt,d);ans+=calc1(rt,t,d);
                        ans+=calc1(t,s,d);ans+=calc1(t,rt,d);ans+=calc1(t,t,d);
                    }
                }
            }
            write(ans);putchar('\n');
        }
        fclose(stdin);
        fclose(stdout);
        return 0;
    }
    if(c==2){
        for(int i=1;i<=m;i++){
            long long s=read(),t=read(),tp1=read(),tp2=read(),d=read();
            if(tp1==0&&tp2==0&&s!=t){
                ans=0;
            }
            else{
                ans=1;
            }
            if(tp1==1&&tp2==1){
                ans=querydis(s,t)+1;
            }
            write(ans);putchar('\n');
        }
        fclose(stdin);
        fclose(stdout);
        return 0;
    }
    if(c==3||c==4){
        for(int i=1;i<=m;i++){
            long long s=read(),t=read(),tp1=read(),tp2=read(),d=read();ans=calc3(s,t);write(ans);putchar('\n');
        }
        fclose(stdin);
        fclose(stdout);
        return 0;
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
