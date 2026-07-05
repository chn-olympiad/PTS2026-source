#include<bits/stdc++.h>
#define raed read
#define Spa putchar(' ')
#define Nxt puts("")
#define Pline puts("--------------------")
namespace FastIO{
    int read_x,read_f,write_top;
    char read_char;
    int write_st[20];
    int read(int &x){
        x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            x=(x<<1)+(x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return x=x*read_f;
    }
    int read(){
        read_x=0;
        read_f=1;
        read_char=getchar();
        while(!isdigit(read_char)){
            if(read_char=='-')read_f=-1;
            read_char=getchar();
        }
        while(isdigit(read_char)){
            read_x=(read_x<<1)+(read_x<<3)+(read_char-'0');
            read_char=getchar();
        }
        return read_x*read_f;
    }
    void write(int x){
        if(x<0)putchar('-'),x=-x;
        do{
            write_st[++write_top]=x%10;
            x/=10;
        }while(x);
        while(write_top)putchar(write_st[write_top--]+'0');
    }
    void tomax(int &x,int y){
        if(x<y)x=y;
        return ;
    }
    void tomin(int &x,int y){
        if(x>y)x=y;
        return ;
    }
}
using namespace FastIO;
using namespace std;
const int N=205,mod=998244353;
int n,k;
char s[N];
bool checkin(int l,int r,int x){
    return l<=x&&x<=r;
}
namespace Subtask1{
int mxlen,S;
int pre[20];
char t[20];
int gethash(int l,int r){
    return pre[r]-(pre[l-1]<<r-l+1);
}
bool check(){
    pre[0]=1;
    for(int i=1;i<=mxlen;i++)
        pre[i]=(pre[i-1]<<1)+(t[i]^'0');
    bool flag=0;
    for(int i=1;i+n-1<=mxlen;i++)
        if(gethash(i,i+n-1)==S)
            flag=1;
    if(!flag)return false;
    // Pline;
    int cnt=0;
    for(int l=1;l<=mxlen;l++){
        for(int r=l;r<=mxlen;r++){
            int T=gethash(l,r),mx=max(r-l+1,n);
            int tmpT=T<<(mx-(r-l+1)),tmpS=S<<(mx-n);
            if(tmpT<tmpS)
                cnt++;
            else if(tmpT==tmpS&&r-l+1<n)
                cnt++;
        }
    }
    // cout<<cnt<<endl;
    return cnt==k;
}
bool dfs(int p){
    if(p==mxlen+1)
        return check();
    t[p]='0';
    if(dfs(p+1))return true;
    t[p]='1';
    if(dfs(p+1))return true;
    return false;
}
void solve(){
    S=0;
    for(int i=1;i<=n;i++)
        S=(S<<1)+(s[i]^'0');
    int ans=-1;
    for(int i=n;i<=15;i++){
        mxlen=i;
        if(dfs(1)){
            ans=i;
            break;
        }
    }
    if(~ans){
        for(int i=1;i<=ans;i++)putchar(t[i]);
        Nxt;
    }else puts("Impossible");
    
}
}
namespace Subtask2{
#define pii pair<int,int>
//答案形如 0...010...010....0
//每一段之间相互独立，每一段中 r-l+1<n 的数对之和 = k
//必然存在一段长度 >=n 的段 
//定义 f[i][0/1] 表示有 i 个合法数对，存在/不存在长度超过 n 的段的最短长度 
//枚举一段长度 len，则满足条件的数对有 \sum_{i=1}^{n-1} len-i+1
int f[2005][2];
pii path[2005][2];
int cal(int l,int r){
    //l+l+1+l+2+...+r
    return (l+r)*(r-l+1)>>1;
}
int cal(int len){
    return cal(max(0,len-n+2),len);
}
void print(int i,int st,bool flag){
    // cout<<i<<''
    if(!i)return ;
    if(!flag)putchar('1');
    // cout<<path[i][st].first<<endl;
    for(int j=path[i][st].first;j>=1;j--)putchar('0');
    print(i-cal(path[i][st].first),path[i][st].second,0);
}
void solve(){
    if(n==1){
        puts("Impossible");
        return ;
    }
    // cout<<cal(1)<<endl;
    // cout<<cal(2)<<endl;
    // cout<<cal(3)<<endl;
    memset(f,0x3f,sizeof(f));
    f[0][0]=1;
    for(int i=0;i<k;i++){
        for(int st=0;st<2;st++){
            if(f[i][st]>=0x3f3f3f3f)continue;
            for(int j=1;i+cal(j)<=k;j++){
                if(f[i+cal(j)][st|(j>=n)]>f[i][st]+j+1){
                    f[i+cal(j)][st|(j>=n)]=f[i][st]+j+1;
                    path[i+cal(j)][st|(j>=n)]={j,st};
                }
            }
        }
    }
    // // Pline;
    if(f[k][1]>=0x3f3f3f3f){
        puts("Impossible");
        return ;
    }
    print(k,1,1),Nxt;
}
#undef pii
}
namespace Subtask3{
#define pii pair<int,int>
int f[2005][105][2][2];
struct Node{
    int i,j,st,val,len;
}path[2005][105][2][2];
int cal(int l,int r){
    return (l+r)*(r-l+1)>>1;
}
void print(int i,int j,int st,int val){
    // cout<<i<<''
    if(!i)return ;
    // cout<<i<<' '<<j<<' '<<st<<' '<<val<<endl;
    if(val==1){
        for(int now=path[i][j][st][val].len;now>=1;now--)putchar('0');
        print(path[i][j][st][val].i,path[i][j][st][val].j,path[i][j][st][val].st,path[i][j][st][val].val);
    }else{
        // cout<<path[i][j][st][val].len<<endl;
        for(int now=path[i][j][st][val].len;now>=1;now--)putchar('1');
        print(path[i][j][st][val].i,path[i][j][st][val].j,path[i][j][st][val].st,path[i][j][st][val].val);
    }
}
void solve(){
    memset(f,0x3f,sizeof(f));
    f[0][0][0][0]=0,f[0][0][0][1]=0;
    for(int i=0;i<k;i++){
        for(int j=0;j<=100;j++){
            for(int st=0;st<2;st++){
                if(f[i][j][st][0]<0x3f3f3f3f){
                    for(int len=1;len<=50;len++){
                        //len*j+len*(len+1)/2
                        int cnt=len*j+len*(len+1)/2;
                        if(i+cnt>k)break;
                        if(f[i+cnt][j+len][st][1]>f[i][j][st][0]+len){
                            f[i+cnt][j+len][st][1]=f[i][j][st][0]+len;
                            path[i+cnt][j+len][st][1]={i,j,st,0,len};
                        }
                    }
                }
                if(f[i][j][st][1]<0x3f3f3f3f){
                    for(int len=1;len<=50;len++){
                        int cnt=len*j+cal(max(0,len-n+2),len);
                        if(i+cnt>k)break;
                        // if(i+cnt==3&&j+min(len,n-1)==1&&st==1)cout<<i<<' '<<j<<' '<<st<<' '<<len<<endl;
                        if(f[i+cnt][j+min(len,n-1)][st|(len>=n)][0]>f[i][j][st][1]+len){
                            f[i+cnt][j+min(len,n-1)][st|(len>=n)][0]=f[i][j][st][1]+len;
                            path[i+cnt][j+min(len,n-1)][st|(len>=n)][0]={i,j,st,1,len};
                        }
                    }
                }
            }
        }
    }
    // cout<<path[3][1][1][0].len<<endl;
    // write(f[1][1][0][1]),Nxt;
    int mi=0x3f3f3f3f;
    for(int i=0;i<=100;i++){
        tomin(mi,f[k][i][1][0]);
        tomin(mi,f[k][i][1][1]);
    }
    if(mi==0x3f3f3f3f)puts("Impossible");
    else{
        for(int i=0;i<=100;i++){
            if(f[k][i][1][0]==mi){
                // cout<<k<<' '<<i<<' '<<1<<' '<<0<<endl;
                print(k,i,1,0),Nxt;
                break;
            }
            if(f[k][i][1][1]==mi){
                // cout<<k<<' '<<i<<' '<<1<<' '<<1<<endl;
                print(k,i,1,1),Nxt;
                break;
            }
        }
    }
}
#undef pii
}
namespace Subtask4{
int nxt[N];
int trans[N][2];
int L[N][2];
int f[2005][95][205][2];
struct Node{
    int i,j,now,st,val;
}path[2005][95][205][2];
char t[N];
//f[i][j][now][0/1] 表示现在有 i 个合法点对,j 个合法左端点，匹配了 S[1,now]，匹配到/不到 n
//考虑加入一个点，如果失配，那么将匹配了 S[1,now] -> S[1,now']，我们预处理出了这样
void init(){
    nxt[0]=0,nxt[1]=0;
    for(int i=2,j=0;i<=n;i++){
        while(j&&s[j+1]!=s[i])j=nxt[j];
        if(s[j+1]==s[i])j++;
        nxt[i]=j;
    }
}
int cal(int len){
    int res=0;
    for(int i=1;i<=len;i++){
        bool flag=0;
        for(int j=1;j<=n&&i+j-1<=len;j++){
            if(t[i+j-1]==s[j])continue;
            if(t[i+j-1]<s[j])
                res++;
            flag=1;
            break;         
        }
        if(!flag){
            if(len-i+1<n)res++;
        }
    }
    return res;
}
void print(int i,int j,int now,int st){
    if(!i)return ;
    print(path[i][j][now][st].i,path[i][j][now][st].j,path[i][j][now][st].now,path[i][j][now][st].st);
    putchar(path[i][j][now][st].val+'0');
}
void solve(){
    for(int i=1;i<=n;i++){
        int j=i;
        while(j&&s[j+1]!='0')j=nxt[j];
        if(s[j+1]=='0')j++;
        trans[i][0]=j;

        j=i;
        while(j&&s[j+1]!='1')j=nxt[j];
        if(s[j+1]=='1')j++;
        trans[i][1]=j;
    }
    for(int now=1;now<=n;now++){
        t[now]=s[now];
        for(int val=0;val<2;val++){
            t[now+1]='0'+val;
            L[now][val]=cal(now+1);
        }
    }
    for(int i=0;i<=k;i++)
        for(int j=0;j<=90;j++)
            for(int now=0;now<=n;now++)
                for(int st=0;st<2;st++)
                    f[i][j][now][st]=0x3f3f3f3f;
    f[0][0][0][0]=1;
    for(int i=0;i<k;i++){
        for(int j=0;j<=90;j++){
            for(int now=0;now<=n;now++){
                for(int st=0;st<2;st++){
                    for(int val=0;val<2;val++){
                        //合法左端点增加 L[now][val] 个 
                        int nxti=i+j+L[now][val],nxtj=j+L[now][val],nxtnow=trans[now][val],nxtst=st|(nxtnow==n);
                        if(f[nxti][nxtj][nxtnow][nxtst]<f[i][j][now][st]+1){
                            f[nxti][nxtj][nxtnow][nxtst]=f[i][j][now][st]+1;
                            path[nxti][nxtj][nxtnow][nxtst]={i,j,now,st,val};
                        }
                    }
                }
            }
        }
    }
    int mi=0x3f3f3f3f;
    for(int j=0;j<=90;j++)
        for(int now=0;now<=n;now++)
            for(int st=0;st<2;st++)
                tomin(mi,f[k][j][now][st]);
    if(mi==0x3f3f3f3f)puts("Impossible");
    else{
        bool flag=0;
        for(int j=0;j<=90;j++)
            for(int now=0;now<=n;now++)
                for(int st=0;st<2;st++){
                    if(flag==0&&f[k][j][now][st]==mi){
                        flag=1;
                        print(k,j,now,st),Nxt;
                    }
                }
    }
}
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int type,t;
    read(type),read(t);
    while(t--){
        read(n),read(k);
        scanf("%s",s+1);
        // Subtask3::solve();
        if(checkin(type,1,3))Subtask1::solve();
        if(checkin(type,4,6))Subtask2::solve();
        if(checkin(type,7,9))Subtask3::solve();
        if(checkin(type,10,20))Subtask4::solve();
    }
}
/*
如此定义
f[i][j][0/1][0/1] 表示有了 i 个合法数对，前面合法的左端点有 j 个，这一段放 0/1，存在/不存在长度>=n 的连续 1 段 
0 1
1 3
1
011
*/