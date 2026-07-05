#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5,M=20;
struct Query{
    int s,t,ox,oy,r,id;
}qs[N];
struct Node{
    vector<int>s;
    int id;
}t[N];
int sid,n,m,head[N],Next[N<<1],ver[N<<1],tot=0,rk[N],dep[N],mx=0,sum[N],ans[N],pa[N],f[N][M],dd[N];
vector<int>s[N];
void insert(int x,int y){
    ver[++tot]=y,Next[tot]=head[x],head[x]=tot;
}
void dfs(int x,int fa){
    dep[x]=0,pa[x]=fa;
    for(int i=head[x];i;i=Next[i]){
        int y=ver[i];
        if(y!=fa)dfs(y,x),dep[x]=max(dep[x],dep[y]+1);
    }
    s[dep[x]].emplace_back(x),mx=max(mx,dep[x]);
}
void dfs2(int x,int fa,int d){
    f[x][0]=fa,dd[x]=d;
    for(int i=1;i<M;++i)f[x][i]=f[f[x][i-1]][i-1];
    for(int i=head[x];i;i=Next[i]){
        int y=ver[i];
        if(y!=fa)dfs2(y,x,d+1);
    }
}
int dis(int x,int y){
    if(dd[x]<dd[y])swap(x,y);
    int s=0;
    for(int i=M-1;i>=0;--i)
        if(dd[f[x][i]]>=dd[y])x=f[x][i],s+=1<<i;
    if(x==y)return s;
    for(int i=M-1;i>=0;--i)
        if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i],s+=1<<(i+1);
    return s+2;
}
bool cmp(Node x,Node y){
    int sx=x.s.size(),sy=y.s.size();
    for(int i=0;i<sx&&i<sy;++i){
        if(x.s[i]<y.s[i])return 1;
        if(x.s[i]>y.s[i])return 0;
    }
    return sx>sy;
}
bool eq(vector<int>x,vector<int>y){
    int sx=x.size(),sy=y.size();
    if(sx!=sy)return 0;
    for(int i=0;i<sx;++i)
        if(x[i]!=y[i])return 0;
    return 1;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&sid,&n);
    for(int i=1;i<n;++i){
        int x,y;
        scanf("%d%d",&x,&y);
        insert(x,y),insert(y,x);
    }
    scanf("%d",&m);
    if(sid==1){
        int p;
        for(int i=1;i<=n;++i){
            int cnt=0;
            for(int j=head[i];j;j=Next[j])cnt++;
            if(cnt==n-1){
                p=i;
                break;
            }
        }
        for(int i=1;i<=m;++i){
            int s,t,ox,oy,r,ans;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox){
                if(oy){
                    if(s!=p&&t!=p){
                        if(r==1)ans=3;
                        else if(r==2)ans=7;
                        else ans=9;
                    }else if(s!=p&&t==p||s==p&&t!=p){
                        if(r==1)ans=2;
                        else ans=4;
                    }else ans=1;
                }else{
                    if(s!=p&&t!=p){
                        if(r==1)ans=1;
                        else if(r==2)ans=2;
                        else ans=3;
                    }else if(s!=p&&t==p||s==p&&t!=p){
                        if(r==1)ans=1;
                        else ans=2;
                    }else ans=1;
                }
            }else{
                if(oy){
                    if(s!=p&&t!=p){
                        if(r==1)ans=1;
                        else if(r==2)ans=2;
                        else ans=3;
                    }else if(s!=p&&t==p||s==p&&t!=p){
                        if(r==1)ans=1;
                        else ans=2;
                    }else ans=1;
                }else{
                    if(s==t)ans=1;
                    else if(s!=p&&t!=p){
                        if(r>=3)ans=1;
                        else ans=0;
                    }else ans=(r>=2);
                }
            }
            printf("%d\n",ans);
        }
        return 0;
    }
    if(sid==2){
        dfs2(1,0,1);
        for(int i=1;i<=m;++i){
            int s,t,ox,oy,r;
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox&&oy)printf("%d\n",dis(s,t)+1);
            else if(ox||oy)puts("1");
            else if(s==t)puts("1");
            else puts("0");
        }
        return 0;
    }
    if(sid>=5&&sid<=8){
        for(int i=1;i<=m;++i)scanf("%d%d%d%d%d",&qs[i].s,&qs[i].t,&qs[i].ox,&qs[i].oy,&qs[i].r),qs[i].id=i;
        sort(qs+1,qs+m+1,[](Query x,Query y){return x.s<y.s;});
        for(int rt=1,q=1;rt<=n;++rt){
            // printf("%d\n",rt);
            for(int i=0;i<=mx;++i)s[i].clear();
            mx=0,dfs(rt,0),sum[mx+1]=0;
            // for(int i=0;i<=mx;++i){
            //     printf("  %d:",i);
            //     for(int j:s[i])printf("%d ",j);
            //     puts("");
            // }
            for(int i=mx;i;--i)sum[i]=sum[i+1]+s[i].size();
            for(int i:s[0])rk[i]=sum[1]+1;
            for(int i=1;i<=mx;++i){
                int sz=s[i].size();
                for(int j=0;j<sz;++j){
                    int x=s[i][j];
                    t[j].s.clear(),t[j].id=x;
                    // dfs2(x,x,j);
                    for(int k=head[x];k;k=Next[k]){
                        int y=ver[k];
                        if(dep[y]<dep[x])t[j].s.emplace_back(rk[y]);
                    }
                    sort(t[j].s.begin(),t[j].s.end());
                    // if(rt==3&&x==4)
                    //     for(int d:t[j].s)cout<<"  "<<d<<endl;
                }
                sort(t,t+sz,cmp);
                for(int j=0,k=0;j<sz;j=k){
                    while(k<sz&&eq(t[j].s,t[k].s))k++;
                    for(int l=j;l<k;++l)rk[t[l].id]=sum[i+1]+j+1;
                }
            }
            while(q<=m&&qs[q].s==rt)ans[qs[q].id]=(rk[qs[q].t]<=qs[q].r),q++;
            // cout<<rt<<endl;
            // for(int i=1;i<=n;++i)cout<<rk[i]<<' ';
            // puts("");
        }
        for(int i=1;i<=m;++i)printf("%d\n",ans[i]);
        return 0;
    }
    return 0;
}