#include<bits/stdc++.h>
using namespace std;
template<class T>
void Cmin(T &x,T y){ x=(x<y?x:y); }
const int N=205,K=3005,INF=0x3f3f3f3f;
int sid,n,k,sqk,fail[N],val[N],nxt[N][2],add[N][2];
int Tie(int i,int j,int p,int w,int c){
    return (((i*85+j)*N+p)*2+w)*2+c;
}
void ITie(int x,int &i,int &j,int &p,int &w,int &c){
    c=x%2,x/=2;
    w=x%2,x/=2;
    p=x%N,x/=N;
    j=x%85,x/=85;
    i=x;
}
struct Node{
    int val,last;
    // li,lj,lp,lw,lc;
}f[K][85][N][2],ans;
char s[N];
void Work(){
    cin>>n>>k>>(s+1),sqk=sqrt(k*2)+1;
    for(int i=2,j=0;i<=n;++i){
        while(j&&s[j+1]!=s[i]) j=fail[j];
        j+=(s[j+1]==s[i]);
        fail[i]=j;
    }
    // for(int i=1;i<=n;++i) printf("%d%c",fail[i]," \n"[i==n]);
    for(int i=0;i<=n;++i){
        for(int c:{0,1}){
            int p=i,cnt=0;
            while(p&&s[p+1]!=c+'0'){
                cnt+=(s[p+1]>c+'0');
                p=fail[p];
            }
            nxt[i][c]=p+(s[p+1]==c+'0');
            while(p){
                cnt+=(s[p+1]>c+'0');
                p=fail[p];
            }
            add[i][c]=cnt+(s[p+1]>c+'0');
            // printf("%d %d %d %d\n",i,c,nxt[i][c],add[i][c]);
        }
    }
    for(int i=1;i<=n;++i) val[i]=val[fail[i]]+1;
    --val[n];
    for(int i=0;i<=k;++i)
        for(int j=0;j<=sqk;++j)
            for(int p=0;p<=n;++p)
                for(int w:{0,1}) f[i][j][p][w]={INF,0};
    f[0][0][0][0].val=0,ans.val=INF;
    queue<int> q;
    q.push(0);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        int i,j,p,w,tmp;
        ITie(u,i,j,p,w,tmp);
        if(i==k&&w&&f[i][j][p][w].val<ans.val) ans={f[i][j][p][w].val,Tie(i,j,p,w,0)};
        for(int c:{0,1}){
            int np=nxt[p][c],ni=i+j+add[p][c]+val[np],nj=j+add[p][c],nw=w|(np==n);
            if(ni>k||nj>sqk) continue;
            // printf("%d %d\n",p,np);
            if(f[ni][nj][np][nw].val>f[i][j][p][w].val+1){
                f[ni][nj][np][nw]={f[i][j][p][w].val+1,Tie(i,j,p,w,c)};
                q.push(Tie(ni,nj,np,nw,0));
            }
        }
    }
    // for(int i=0;i<=k;++i){
    //     for(int j=0;j<=sqk;++j){
    //         for(int p=0;p<=n;++p){
    //             for(int w:{0,1}){
    //                 if(f[i][j][p][w].val>=INF) continue;
    //                 if(i==k&&w&&f[i][j][p][w].val<ans.val){
    //                     ans={f[i][j][p][w].val,Tie(i,j,p,w,0)};
    //                 }
    //                 // printf("%d %d %d %d %d\n",i,j,p,w,f[i][j][p][w].val);
    //                 for(int c:{0,1}){
    //                     int np=nxt[p][c];
    //                     if(i+j+add[p][c]+val[np]>k||j+add[p][c]>sqk) continue;
    //                     // printf("%d %d\n",p,np);
    //                     if(f[i+j+add[p][c]+val[np]][j+add[p][c]][np][w|(np==n)].val>f[i][j][p][w].val+1){
    //                         f[i+j+add[p][c]+val[np]][j+add[p][c]][np][w|(np==n)]={f[i][j][p][w].val+1,Tie(i,j,p,w,c)};
    //                     }
    //                 }
    //             }
    //         }
    //     }
    // }
    if(ans.val>=INF) puts("Impossible");
    else{
        // printf("%d\n",ans.val);
        int i,j,p,w,c;
        ITie(ans.last,i,j,p,w,c);
        // printf("%d %d %d %d %d %d\n",i,j,p,w,c,ans.val);
        string out;
        while(i||j||p||w){
            ITie(f[i][j][p][w].last,i,j,p,w,c);
            // printf("%d %d %d %d %d\n",i,j,p,w,c);
            out+=(c+'0');
        }
        reverse(out.begin(),out.end());
        printf("%s\n",out.data());
    }
}
int main(){
    freopen("string.in","r",stdin),freopen("string.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    int T;
    cin>>sid>>T;
    while(T--) Work();
    fclose(stdin),fclose(stdout);
    return 0;
}