#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define forto(i,a,b) for(int i(a),_##i(b);i<=_##i;i++)
#define forbk(i,a,b) for(int i(a),_##i(b);i>=_##i;i--)
#define forv(i,a) for(int i(0),_##i(a);i<_##i;i++)
#define il inline
#define mkp make_pair
#define eb emplace_back
using namespace std;
il int read(){
    int x=0,f=1;char c=getchar();
    while(c<'0'||'9'<c){if(c=='-')f=-1;c=getchar();}
    while('0'<=c&&c<='9')x=x*10+(c-'0'),c=getchar();
    return x*f;
}

const int N=405,K=3005,INF=0x3f3f3f3f;
int cid,n,kmx,len[N];
char tmp[K];
bool s[N];

namespace f{
    bool s1[N];
    il bool chk(int len){
        int cnt=0;bool hv=0;
        forto(i,1,len){
            forto(j,i,len){
                if(s1[j]!=s[j-i+1]){
                    if(!s1[j])cnt+=len-j+1;
                    break;
                }else{
                    if(j-i+1>=n){hv=1;break;}
                    cnt++;
                }
            }
        }
        return hv&&cnt==kmx;
    }
    il void work(){
        forto(len,1,15){
            forv(t,1<<len){
                forto(i,1,len)s1[i]=t>>(i-1)&1;
                if(chk(len)){
                    forto(i,1,len)printf("%d",(int)s1[i]);printf("\n");
                    return;
                }
            }
        }
        puts("Impossible");
    }
};
namespace f0{
    int f[2][K];pair<pii,int>pre[2][K];
    il void work(){
        memset(f,INF,sizeof(f)),memset(pre,0,sizeof(pre));
        f[0][0]=0;
        forto(i,1,kmx){
            int w=0;
            forto(j,1,i)w+=min(j,n-1);
            if(w>kmx)break;
            forto(j,0,kmx-w)forv(c,2)if(f[c][j]!=INF){
                int d=c;if(i>=n)d=1;
                if(f[d][j+w]>f[c][j]+i+1){
                    f[d][j+w]=f[c][j]+i+1,pre[d][j+w]={{c,j},i};
                }
            }
        }
        if(f[1][kmx]==INF)puts("Impossible");
        else{
            vector<int>v;
            int x=1,y=kmx;
            while(pre[x][y].second){
                pair<pii,int> t=pre[x][y];
                v.eb(t.second),x=t.first.first,y=t.first.second;
            }
            forv(i,v.size()){
                if(i)putchar('1');
                while(v[i]--)putchar('0');
            }
            putchar('\n');
        }
    }
};

il void work(){
    n=read(),kmx=read(),scanf("%s",tmp+1);
    forto(i,1,n)s[i]=(tmp[i]=='1');
    if(1<=cid&&cid<=3)f::work();
    else if(4<=cid&&cid<=6)f0::work();
    else puts("Impossible");
}

signed main(){
    freopen("string.in","r",stdin),freopen("string.out","w",stdout);
    cid=read();int t=read();
    while(t--)work();   
    return 0;
}
/*
s 全为 0，t 只有全为 0 且长度 < s 的才能贡献
t 的 0 连续段 >|s| 没用，<|s| 可以 dp，能凑出贡献为 i 的最小长度

s 全为 1，t <|s| 的全能凑出，=|s| 的考虑是否全 1
枚举 |t|，然后只要考虑能塞几个 |t| 全 1 进去
*/