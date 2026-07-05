#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int maxn=105;
const int maxm=3e4+5;
int C,T,a[maxn][maxn],b[maxm],d[maxm];
void init(int c,int t){
    C=c,T=t;
}
int ch[maxm],ans[maxm],x[maxm],y[maxm];
bool vis[maxm];

int calc(int l,int r,int n){
    int p=0,q=0;
    if(l==0) p=n;
    else p=x[l-1];

    if(r==n-1) q=n;
    else q=y[r+1];
    return min(p,q);
}
bool check(int n){
    x[0]=ch[0],y[n-1]=ch[n-1];
    for(int i=1;i<=n-1;i++) x[i]=min(x[i-1],ch[i]);
    for(int i=n-2;i>=0;i--) y[i]=min(y[i+1],ch[i]);

    for(int i=0;i<=n-1;i++){
        for(int j=0;j<=n-1;j++){
            if(calc(i,j,n)!=a[i][j]) return 0;
        }
    }
    return 1;
}
bool ok=0;
void dfs(int n,int m){
    if(m==n){
        if(check(n)==1){
            ok=1;
            for(int i=0;i<=n-1;i++) ans[i]=ch[i];
        }
        return;
    }
    for(int i=0;i<=n-1;i++){
        if(vis[i]==0){
            vis[i]=1,ch[m]=i;
            dfs(n,m+1),vis[i]=0;
            if(ok==1) return;
        }
    }
}

struct node{
    int l,r,x;
}p[maxm];

bool cmp(node a,node b){
    if(a.x!=b.x) return a.x>b.x;
    if(a.l!=b.l) return a.l<b.l;
    return a.r<b.r;
}
std::vector<int> perm(int n){
    vector<int> res;
    for(int i=0;i<=n-1;i++) vis[i]=0;
    if(C<=3){
        for(int i=0;i<=n-1;i++){
            for(int j=i;j<=n-1;j++){
                a[i][j]=query(i,j);
            }
        }
        ok=0,dfs(n,0);
        for(int i=0;i<=n-1;i++) res.push_back(ans[i]);
    }
    else if(C>=9 && C<=10){
        for(int i=0;i<=n-1;i++) b[i]=query(0,i),d[i]=-1;
        vis[0]=1;
        d[0]=0;
        for(int i=n-1;i>=1;i--){
            if(b[i]!=b[i-1]) d[i]=b[i-1],vis[d[i]]=1;
        }
        vector<int> cur;
        for(int i=0;i<=n-1;i++){
            if(vis[i]==0) cur.push_back(i);
        }
        for(int i=0;i<=n-1;i++){
            if(d[i]==-1) d[i]=cur[cur.size()-1],cur.pop_back();
        }
        for(int i=0;i<=n-1;i++) res.push_back(d[i]);
    }
    else{
        for(int i=0;i<=n-1;i++) x[i]=y[i]=0,d[i]=-1;
        x[n-1]=y[0]=n;
        int pos=0;
        for(int i=n-2;i>=0;i--){
            int tmp=query(0,i);
            if(tmp==0){
                pos=i+1;
                break;
            }
            x[i]=tmp;
        }
        for(int i=1;i<=n-1;i++){
            if(i==pos+1) break;
            int tmp=query(i,n-1);
            if(tmp==0) break;
            y[i]=tmp;
        }

        for(int i=n-1;i>=1;i--){
            if(x[i]!=x[i-1]) d[i]=x[i-1],vis[d[i]]=1;
        }
        for(int i=0;i<=n-2;i++){
            if(y[i]!=y[i+1]) d[i]=y[i+1],vis[d[i]]=1;
        }

        int lst=0,cnt=0;
        for(int i=0;i<=n-1;i++){
            if(d[i]!=-1){
                if(lst<i) p[++cnt].l=lst,p[cnt].r=i-1,p[cnt].l=lst;
                lst=i+1;
            }
        }
        if(lst<=n-1) p[++cnt].l=lst,p[cnt].r=n-1;
        for(int i=1;i<=cnt;i++){
            p[i].x=max(x[p[i].l-1],y[p[i].l+1]);
        }
        sort(p+1,p+1+cnt,cmp);

        vector<int> cur;
        for(int i=0;i<=n-1;i++){
            if(vis[i]==0) cur.push_back(i);
        }
        for(int i=1;i<=cnt;i++){
            for(int j=p[i].l;j<=p[i].r;j++){
                d[j]=cur[cur.size()-1],cur.pop_back();
            }
        }
        for(int i=0;i<=n-1;i++) res.push_back(d[i]);
    }
    return res;
}
