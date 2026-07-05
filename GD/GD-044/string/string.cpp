#include <bits/stdc++.h>
#define vector basic_string
#define pii array<int,2>
using namespace std;
int read(){
    int s=0,f=1;
    char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        s=s*10+(ch-'0');
        ch=getchar();
    }
    return s*f;
}
int c,t;
bool St;
#define int short
namespace KLY{
    char s[210];
    bitset<10010> res;
    int lim=80;
    int n,k,ans,bor[210],ne[210],f[210][3010][81][2];
    pii spr[210][2];
    array<short,4> pr[210][3010][81][2],rep;
    int mlen;
    struct node{
        int pos,sum,cnt,op,w;
        bool operator <(const node a)const{
            return w>a.w;
        }
    };
    priority_queue<node>q;
    void solve(){
        if(c>=16) lim=min<int>(80,sqrt(k)*2+2);
        n=read(),k=read();
        scanf("%s",s+1);
        for(int i=1;i<=n;i++) bor[i]=ne[i]=0;
        bor[1]=1;
        for(int i=2,j=0;i<=n;i++){
            while(j&&s[j+1]!=s[i]) j=ne[j];
            if(s[j+1]==s[i]) j++;
            ne[i]=j;
            bor[i]=bor[ne[i]]+1;
        }
        bor[n]--;
        for(int i=1,pos,cnt;i<=n;i++){
            for(int ss:{0,1}){
                pos=i,cnt=0;
                while(pos&&s[pos+1]-'0'!=ss){
                    if(!ss) cnt+=bor[pos]-bor[ne[pos]];
                    pos=ne[pos];
                }
                spr[i][ss]={pos,cnt};
            }
        }
        memset(f,0x3f,sizeof f);
        int inf=f[0][0][0][0];
        auto upc=[&](int x,int y,int p,int z,int w){
            auto upd=[&](int ss){
                int pos=x,sum=y,cnt=p,op=z;
                cnt+=spr[pos][ss][1],pos=spr[pos][ss][0];
                if(s[pos+1]-'0'==ss){
                    if(!ss){
                        cnt+=bor[pos]+1-bor[pos+1];
                        if(pos==n-1) cnt--;
                    }
                    pos++;
                }
                if(pos==0) cnt+=(!ss);
                sum+=cnt+bor[pos];
                op|=(pos==n);
                if(cnt<=lim&&sum<=k&&f[pos][sum][cnt][op]>w+1){
                    f[pos][sum][cnt][op]=w+1;
                    pr[pos][sum][cnt][op]={x,y,p,z+ss*3};
                    q.push({pos,sum,cnt,op,w+1});
                }
            };
            upd(0),upd(1);
        };
        rep[0]=-1;
        f[0][0][0][0]=0;
        q.push({0,0,0,0,0});
        while(!q.empty()){
            auto [x,y,p,z,w]=q.top();q.pop();
            if(f[x][y][p][z]!=w) continue;
            if(y==k&&z){
                rep={x,y,p,z};
                break;
            }
            upc(x,y,p,z,w);
        }
        // if(rep[0]==-1){
        //     mlen=30000;
        //     for(int i=1;i<=lim;i++)
        //         for(int j=0;j<=n;j++)
        //             for(int s=0;s<=k;s++){
        //                 for(int op:{0,1}){
        //                     if(f[j][s][i][op]==inf) continue;
        //                     if(s==k&&op)
        //                         if(f[j][s][i][op]<mlen){
        //                             mlen=f[j][s][i][op];
        //                             rep={j,s,i,op};
        //                         }
        //                     upc(j,s,i,op,f[j][s][i][op]);
        //                 }
        //             }
        // }
        if(rep[0]==-1){
            puts("Impossible");
            return ;
        }
        // printf("cnt=%d\n",rep[2]);
        int len=f[rep[0]][rep[1]][rep[2]][rep[3]];
        for(int i=len;i;i--){
            res[i]=0;
            if(pr[rep[0]][rep[1]][rep[2]][rep[3]][3]>=3)
                res[i]=1,pr[rep[0]][rep[1]][rep[2]][rep[3]][3]-=3;
            rep=pr[rep[0]][rep[1]][rep[2]][rep[3]];
        }
        for(int i=1;i<=len;i++) putchar('0'+(int)(res[i]));
        puts("");
    }
}
#undef int
bool Ed;
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    // clock_t st=clock();
    c=read(),t=read();
    while(t--) KLY::solve();
    // fprintf(stderr,"%.2lfs\n",(clock()-st)*1.0/CLOCKS_PER_SEC);
    // fprintf(stderr,"%.2lfMb\n",(&St-&Ed)/1048576.0);
    return 0;
}