#include<bits/stdc++.h>
using namespace std;
#define db(x...) fprintf(stderr,x)
const int N=205,M=3005;
int n,m,a[N],b[N];
int T,tid;
namespace dp{
    const int T=152*152/2,D=2005;
    int son[T][2],q[T],hd,tl,tot,fl[T];
    int lcp[T],tp[T],ep;
    void build(){
        hd=1,tl=0;
        for(int i=0;i<2;++i)
            if(son[0][i]) q[++tl]=son[0][i];
        while(hd<=tl){
            int u=q[hd++];
            for(int i=0;i<2;++i)
                if(son[u][i]) fl[son[u][i]]=son[fl[u]][i],q[++tl]=son[u][i];
                else son[u][i]=son[fl[u]][i];
            // db("%d:%d %d\n",u,son[u][0],son[u][1]);
        }
    }
    int b[N];
    void in(int l,int now){
        reverse(b+1,b+1+l);
        int j=0;
        while(j<l&&j+2<=n&&b[j+1]==a[j+2]) ++j;
        lcp[now]=j,tp[now]=(b[j+1]<a[j+2]);
        reverse(b+1,b+1+l);
    }
    void init(){
        for(int i=0;i<=tot;++i) son[i][0]=son[i][1]=fl[i]=0;
        tot=0;
        for(int i=n;i;--i){
            int now=0,top=0;
            for(int j=i;j;--j){
                if(!son[now][a[j]]) son[now][a[j]]=++tot;
                now=son[now][a[j]];
                b[++top]=a[j];
                in(top,now);
                // db("%d to %d:%d,lcp %d\n",i,j,now,lcp[now]);
            }
            if(i==n) ep=now;
        }
        build();
    }
    struct node{
        int f,i,j,p,c;
    }f[D][T][2];
    int ans[M<<1];
    void putt(int j,int p){
        // db("!!!!!!!\n");
        // db("%d %d!!!\n",j,p);
        int top=0,i=m;
        while(j){
            node t=f[i][j][p];
            ans[++top]=t.c;
            i=t.i,j=t.j,p=t.p;
        }
        for(int i=1;i<=top;++i) printf("%d",ans[i]);
        printf("\n");
    }
    void slv(){
        init();
        const int inf=1e7;
        for(int j=0;j<=m;++j)
            for(int i=0;i<=tot;++i)
                for(int p=0;p<2;++p) f[j][i][p]={inf,0,0,0,0};
        f[0][0][0]={0,0,0,0,0};
        for(int i=0;i<=m;++i)
            for(int j=0;j<=tot;++j)
                for(int p=0;p<2;++p)
                    if(f[i][j][p].f<inf){
                        // db("f(%d,%d,%d)=%d\n",i,j,p,f[i][j][p].f);
                        int w=0,r=son[j][0],p2=p|(r==ep);
                        if(a[1]==0){
                            if(lcp[j]+1==n) w=n-1;
                            else if(tp[j]) w=f[i][j][p].f+1;
                            else w=lcp[j]+1;
                        }else w=f[i][j][p].f+1;
                        if(i+w<=m){
                            // db("0 shua %d %d %d\n",i+w,r,p2);
                            if(f[i+w][r][p2].f>f[i][j][p].f+1){
                                f[i+w][r][p2]={f[i][j][p].f+1,i,j,p,0};
                            }
                        }

                        w=0,r=son[j][1],p2=p|(r==ep);
                        if(a[1]==1){
                            if(lcp[j]+1==n) w=n-1;
                            else if(tp[j]) w=f[i][j][p].f+1;
                            else w=lcp[j]+1;
                        }else w=0;
                        if(i+w<=m){
                            // db("1 shua %d %d %d\n",i+w,r,p2);
                            if(f[i+w][r][p2].f>f[i][j][p].f+1){
                                f[i+w][r][p2]={f[i][j][p].f+1,i,j,p,1};
                            }
                        }
                    }
        int mn=-1;
        for(int j=0;j<=tot;++j)
            if(f[m][j][1].f<inf){
                // db("%d %d!!\n",j,1);
                if(mn<0||f[m][mn][1].f>f[m][j][1].f) mn=j;
                // db("mn %d\n",mn);
            }
        if(mn>=0)
            putt(mn,1);//,db("?????????????????\n");
        else
            printf("Impossible\n");
    }
}
namespace DF{
    const int B=15;
    int ans,c[B+5],b[B+5];
    bool have=0;
    int cmp(int *b,int m){
        bool f=0;
        int t=0;
        for(int i=1;i<=m;++i){
            if(!f&&i<=n&&b[i]!=a[i]){
                if(b[i]>a[i]) return t;
                else f=1;
                // db("%d??%d %d\n",i,b[i],a[i]);
            }
            if(!f&&i>=n){
                have=1;
                return t;
            }
            if(f||i<n) ++t;//,db("%d!%d\n",i,n);
        }
        return t;
    }
    int check(int m){
        // db("----");
        // for(int i=1;i<=m;++i) db("%d",b[i]);
        // db("\n");
        int s=0;
        have=0;
        for(int i=1;i<=m;++i)
            s+=cmp(b+i-1,m-i+1);//,db("st %d\n",i);
        // db("s %d,have %d\n",s,(int)have);
        return s;
    }
    void dfs(int u){
        int w=check(u);
        if(w>m) return ;
        if(w==m&&have&&ans>u){
            ans=u;
            for(int i=1;i<=u;++i) c[i]=b[i];
        }
        if(u>=ans) return ;
        b[u+1]=1,dfs(u+1),b[u+1]=0,dfs(u+1);
    }
    void slv(){
        ans=B+1;
        b[1]=1,dfs(1),b[1]=0,dfs(1);
        if(ans>B) printf("Impossible\n");
        else{
            for(int i=1;i<=ans;++i) printf("%d",c[i]);
            printf("\n");
        }
    }
}
namespace s0{

    int val[M],f[M][2];
    struct node{
        int k,p,l;
    }pre[M][2];
    int ans[M],top;
    void putt(int k,int p){
        if(!k) return ;
        putt(pre[k][p].k,pre[k][p].p);
        // db("%d %d %d\n",k,p,pre[k][p].l);
        if(pre[k][p].k) ans[++top]=1;
        for(int i=1;i<=pre[k][p].l;++i) ans[++top]=0;
    }
    void slv(){
        int inf=1e7;
        for(int i=1;i<=m;++i){
            int w=0;
            for(int j=1;j<=i&&j<n;++j) w+=i-j+1;
            val[i]=w;
            f[i][0]=f[i][1]=inf;
            pre[i][0]={0,0,0};
            pre[i][1]={0,0,0};
        }
        f[0][0]=0,f[0][1]=inf;
        // db("%d??\n",val[n]);
        for(int i=0;i<m;++i){
            for(int j=1;j<=m&&i+val[j]<=m;++j){
                int w=f[i][0]+j+(i!=0);
                if(w<f[i+val[j]][0]){
                    f[i+val[j]][0]=w,pre[i+val[j]][0]={i,0,j};
                }
                if(j>=n&&w<f[i+val[j]][1]){
                    // db("?????\n");
                    f[i+val[j]][1]=w,pre[i+val[j]][1]={i,0,j};
                }
                w=f[i][1]+j+(i!=0);
                if(w<f[i+val[j]][1]){
                    f[i+val[j]][1]=w,pre[i+val[j]][1]={i,1,j};
                }
            }
            // db("%d:%d %d\n",i,f[i][0],f[i][1]);
        }
        if(f[m][1]==inf) printf("Impossible\n");
        else{
            putt(m,1);
            reverse(ans+1,ans+1+top);
            for(int i=1;i<=top;++i) printf("%d",ans[i]);
            printf("\n");
            top=0;
        }
    }
}
namespace s1{
    const int inf=1e7;
    int f[M][N][2];
    struct node{
        int i,j,p,c;
    }pre[M][N][2];
    int ans[M];


    void calc(int p){
        int s=0;
        for(int i=1;i<=p;++i){
            bool f=0;
            int t=0;
            for(int j=i;j<=p;++j){
                if(!f&&j-i+1<=n&&ans[j]!=a[j-i+1]){
                    if(ans[j]>a[j-i+1]) break;
                    f=1;
                }
                if(!f&&j-i+1>=n) break;
                if(f||j-i+1<n) ++t;
            }
            // db("%d:%d\n",i,t);
            s+=t;
        }
        // db("%d??\n",s);
    }



    void putf(int i,int j,int p){
        node now={i,j,p,0};
        int top=0;
        for(;now.i;){
            ans[++top]=pre[now.i][now.j][now.p].c;
            now=pre[now.i][now.j][now.p];
        }
        // reverse(ans+1,ans+1+top);
        for(int i=1;i<=top;++i) printf("%d",ans[i]);
        printf("\n");
        calc(top);
    }
    void slv(){
        for(int i=0;i<=m;++i)
            for(int j=0;j<=n;++j)
                for(int p=0;p<2;++p) f[i][j][p]=inf;
        f[0][0][0]=0;
        for(int i=0;i<=m;++i)
            for(int j=0;j<n;++j)
                for(int p=0;p<2;++p)
                    if(f[i][j][p]<inf){
                        // db("f(%d,%d,%d)=%d\n",i,j,p,f[i][j][p]);
                        int w=f[i][j][p];
                        if(i+w+1<=m){
                            // db("0shua %d %d %d:%d\n",i+w+1,0,p,f[i][j][p]+1);
                            if(w+1<f[i+w+1][0][p]){
                                f[i+w+1][0][p]=w+1;
                                pre[i+w+1][0][p]={i,j,p,0};
                            }
                        }
                        w=(j==n-1?n-1:f[i][j][p]+1);
                        if(i+w<=m){
                            int p2=p||(j==n-1);
                            // db("1shua %d %d %d:%d\n",i+w,min(j+1,n-1),p2,f[i][j][p]+1);
                            if(f[i][j][p]+1<f[i+w][min(j+1,n-1)][p2]){
                                f[i+w][min(j+1,n-1)][p2]=f[i][j][p]+1;
                                pre[i+w][min(j+1,n-1)][p2]={i,j,p,1};
                            }
                        }
                    }
        int mn=-1;
        for(int j=0;j<n;++j)
            if(f[m][j][1]<inf){
                if(mn<0||f[m][mn][1]>f[m][j][1]) mn=j;
            }
        if(mn>=0) putf(m,mn,1);
        else printf("Impossible\n");
    }
}
void slv(){
    cin>>n>>m;
    string s;
    cin>>s;
    for(int i=1;i<=n;++i) a[i]=s[i-1]-'0';
    if((4<=tid&&tid<=6)||(n==1&&a[1]==0)){
        s0::slv();
        return ;
    }
    if((7<=tid&&tid<=9)||(n==1&&a[1]==1)){
        s1::slv();
        return ;
    }
    if(tid<=3) DF::slv();
    else dp::slv();
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    cin>>tid>>T;
    while(T--) slv();
    fclose(stdin);
    fclose(stdout);
    return 0;
}
//10:16
