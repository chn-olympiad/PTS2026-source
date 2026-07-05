#include<bits/stdc++.h>
using namespace std;
int tid,n,m,ru[100005],fa[100005][17],dep[100005],r[100005],a[100005],nwrk,idx,rt;
vector<int> g[100005],tmp[100005];
int check(int x,int y,int ct,int rk){
    if(x==ct){
        if(y==ct||rk>1) return 1;
        return 0;
    }
    else{
        if(y==x) return 1;
        if(y==ct&&rk>1) return 1;
        if(rk>2) return 1;
        return 0;
    }
}
void dfs(int x,int fth){
    dep[x]=dep[fth]+1;
    fa[x][0]=fth;
    for(int i=1;i<=16;i++){
        fa[x][i]=fa[fa[x][i-1]][i-1];
    }
    for(int y:g[x]){
        if(y!=fth){
            dfs(y,x);
        }
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=16;i>=0;i--){
        if(dep[fa[x][i]]>=dep[y]){
            x=fa[x][i];
        }
    }
    if(x==y) return x;
    for(int i=16;i>=0;i--){
        if(fa[x][i]!=fa[y][i]){
            x=fa[x][i];
            y=fa[y][i];
        }
    }
    return fa[x][0];
}
bool cmp(int x,int y){
    return r[x]<r[y];
}
int check(vector<int> va,vector<int> vb){
    int la=va.size(),lb=vb.size();
    for(int i=0;i<la&&i<lb;i++){
        if(r[va[i]]<r[vb[i]]) return 1;
        if(r[va[i]]>r[vb[i]]) return -1;
    }
    if(la<lb) return -1;
    if(la>lb) return 1;
    return 0;
}
void dfs2(int x,int fth){
    tmp[x].clear();
    if(x!=rt&&g[x].size()==1){
        r[x]=nwrk;
        a[++idx]=x;
        return;
    }
    for(int y:g[x]){
        if(y==fth) continue;
        dfs2(y,x);
        tmp[x].push_back(y);
    }
    sort(tmp[x].begin(),tmp[x].end(),cmp);
    int ok=0;
    for(int i=idx;i>=0;i--){
        if(i==0){
            a[i+1]=x;
            r[x]=1;
            break;
        }
        int op=check(tmp[x],tmp[a[i]]);
        if(op==1){
            a[i+1]=a[i];
            r[a[i]]++;
            ok=1;
        }
        else if(op==-1){
            a[i+1]=x;
            r[x]=r[a[i]]+1;
            ok=1;
            break;
        }
        else{
            a[i+1]=x;
            r[x]=r[a[i]];
            break;
        }
    }
    nwrk+=ok;
    idx++;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>tid>>n;
    if(tid==1){
        int ct=1;
        for(int i=1;i<n;i++){
            int x,y;
            scanf("%d%d",&x,&y);
            ru[x]++;
            ru[y]++;
            if(ru[x]>1) ct=x;
            else if(ru[y]>1) ct=y;
        }
        cin>>m;
        while(m--){
            int x,y,op1,op2,rk,cnt=0;
            scanf("%d%d%d%d%d",&x,&y,&op1,&op2,&rk);
            if(!op1&&!op2){
                printf("%d\n",check(x,y,ct,rk));
            }
            else if(!op1&&op2){
                if(x==ct){
                    cnt+=check(x,x,ct,rk);
                    if(y!=ct) cnt+=check(x,y,ct,rk);
                }
                else{
                    cnt+=check(x,x,ct,rk);
                    if(y!=x) cnt+=check(x,ct,ct,rk);
                    if(y!=x&&y!=ct) cnt+=check(x,y,ct,rk);
                }
                printf("%d\n",cnt);
            }
            else if(op1&&!op2){
                if(x==ct){
                    cnt+=check(x,y,ct,rk);
                    if(y!=x) cnt+=check(y,y,ct,rk);
                }
                else{
                    cnt+=check(x,y,ct,rk);
                    if(y!=x) cnt+=check(ct,y,ct,rk);
                    if(y!=x&&y!=ct) cnt+=check(y,y,ct,rk);
                }
                printf("%d\n",cnt);
            }
            else{
                if(x==ct){
                    cnt+=check(x,x,ct,rk);
                    if(y!=x){
                        cnt+=check(y,y,ct,rk);
                        cnt+=check(x,y,ct,rk);
                        cnt+=check(y,x,ct,rk);
                    }
                }
                else{
                    cnt+=check(x,x,ct,rk);
                    if(y==ct){
                        cnt+=check(y,y,ct,rk);
                        cnt+=check(x,y,ct,rk);
                        cnt+=check(y,x,ct,rk);
                    }
                    else if(y!=x){
                        cnt+=check(y,y,ct,rk);
                        cnt+=check(x,y,ct,rk);
                        cnt+=check(y,x,ct,rk);
                        cnt+=check(ct,ct,ct,rk);
                        cnt+=check(x,ct,ct,rk);
                        cnt+=check(y,ct,ct,rk);
                        cnt+=check(ct,x,ct,rk);
                        cnt+=check(ct,y,ct,rk);
                    }
                }
                printf("%d\n",cnt);
            }
        }
    }
    else if(tid==2){
        for(int i=1;i<n;i++){
            int x,y;
            scanf("%d%d",&x,&y);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        dfs(1,0);
        cin>>m;
        while(m--){
            int x,y,op1,op2,rk;
            scanf("%d%d%d%d%d",&x,&y,&op1,&op2,&rk);
            if(op1&&op2){
                int lc=lca(x,y);
                printf("%d\n",dep[x]+dep[y]-dep[lc]-dep[lc]+1);
            }
            else if(!op1&&!op2){
                if(x==y) puts("1");
                else puts("0");
            }
            else{
                puts("1");
            }
        }
    }
    else{
        for(int i=1;i<n;i++){
            int x,y;
            scanf("%d%d",&x,&y);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        cin>>m;
        while(m--){
            int x,y,op1,op2,rk;
            scanf("%d%d%d%d%d",&x,&y,&op1,&op2,&rk);
            idx=0,nwrk=1;
            rt=x;
            dfs2(x,0);
            for(int i=1;i<=idx;i++){
                if(r[a[i]]==r[y]){
                    if(i<=rk) puts("1");
                    else puts("0");
                    break;
                }
            }
        }
    }
    return 0;
}