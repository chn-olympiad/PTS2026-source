#include <bits/stdc++.h>
using namespace std;
int c,n,x,y;
vector<int> v[100005];
int m,s,t,o1,o2,r,d[100005];int p=0;
int get(int a,int b){
    if(a==p) return b==p?r>=1:r>=2;
    else return b==a?r>=1:(b==p?r>=2:r>=3);
}
int dis[100005],to[100005][25];
void dfs(int w,int fa){
    for(int i=1;i<20;i++) to[w][i]=to[to[w][i-1]][i-1];
    for(auto p:v[w]) if(p!=fa){
        dis[p]=dis[w]+1;
        to[p][0]=w;
        dfs(p,w);
    }
}
int lca(int x,int y){
    if(dis[x]>dis[y]) swap(x,y);
    for(int i=19;i>=0;i--) if(dis[to[y][i]]>=dis[x]) y=to[y][i];
    if(x==y) return x;
    for(int i=19;i>=0;i--) if(to[x][i]!=to[y][i]) x=to[x][i],y=to[y][i];
    return to[x][0];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i=1;i<n;i++){
        scanf("%d%d",&x,&y);
        d[x]++,d[y]++;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for(int i=1;i<=n;i++) if(d[i]==n-1) p=i;scanf("%d",&m);
    //printf("%d\n",p);
    dis[1]=1;
    dfs(1,1);
    while(m--){
        scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
        if(c==1){
            if(!o1&&!o2) printf("%d\n",get(s,t));
            else if(o1&&!o2&&s!=p&&t!=p) printf("%d\n",get(s,t)+get(t,t)+get(p,t));
            else if(o1&&!o2) printf("%d\n",get(p,t)+(s!=p||t!=p?get(t==p?s:t,t):0));
            else if(!o1&&o2&&s!=p&&t!=p) printf("%d\n",get(s,s)+get(s,p)+get(s,t));
            else if(!o1&&o2)printf("%d\n",get(s,p)+(s!=p||t!=p?get(s,s==p?t:s):0));
            else if(o1&&o2&&s!=p&&t!=p) printf("%d\n",get(s,s)+get(s,p)+get(s,t)+get(p,s)+get(p,p)+get(p,t)+get(t,s)+get(t,p)+get(t,t));
            else printf("%d\n",get(p,p)+(s!=p||t!=p?get(p,s==p?t:s)+get(s==p?t:s,p)+get(s==p?t:s,s==p?t:s):0));
        }else if(c==2){
            if(!o1&&!o2) printf("%d\n",s==t);
            else if(!o1||!o2) printf("%d\n",1);
            else{
                int l=lca(s,t);
                printf("%d\n",dis[s]+dis[t]-2*dis[l]+1);
            }
        }
    }
    return 0;
}
