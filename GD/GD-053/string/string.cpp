#include<bits/stdc++.h>
// #define int long long
// #define mod 998244353
using namespace std;
inline int read(){
    int x=0,fl=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')fl=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*fl;
}
const int maxn=55;
const int maxk=2050;
const int inf=1e9;
bool mbe;

int n,k,a[maxn];
char s[maxn];
bool f[maxn+55][maxk][maxn][2];
tuple<int,int,int,int> pre[maxn+55][maxk][maxn][2];
int ans[maxk];
int chk(int len){
    int cnt=0;
    for(int l=1;l<=len;l++){
        for(int r=l;r<=len;r++){
            bool fl=0;for(int k1=1,k2=l;k1<=n&&k2<=r;k1++,k2++){
                if(a[k1]!=ans[k2]){
                    if(a[k1]>ans[k2])fl=1;
                    break;
                }
                if(k2==r)fl=k1<n;
            }
            if(fl)++cnt;
        }
    }
    return cnt;
}
void chk1(int len){
    int cnt=0;
    for(int l=1;l<=len;l++){
        for(int r=l;r<=len;r++){
            bool fl=0;for(int k1=1,k2=l;k1<=n&&k2<=r;k1++,k2++){
                if(a[k1]!=ans[k2]){
                    if(a[k1]>ans[k2])fl=1;
                    break;
                }
                if(k2==r)fl=k1<n;
            }
            if(fl)++cnt,cout<<l<<" "<<r<<"\n";
        }
    }
}
int to[maxn],vk[maxn],vb[maxn],b[maxn];
// namespace sub1{
//     bool f[maxk][maxk][2];
//     tuple<int,int,int,int> pre[maxk][maxk][2];
//     void sovle(){
//         if(n==1){
//             if(k)puts("Impossible");
//             else puts("0");
//             return ;
//         }
//         if(k<n*(n-1)/2){puts("Impossible");return ;}
//         f[0][0][0]=1;
//         for(int i=1;i<=k/(n-1)+50&&i<maxk;i++){
//             for(int j=0;j<i;j++)
//         }
//         puts("Impossible");
//     }
// }
int nxt[maxn];
void work(int TT){
    n=read();k=read();scanf("%s",s+1);
    for(int i=1;i<=n;i++)a[i]=s[i]-'0';a[0]=-1;
    bool fl=1;for(int i=1;i<=n;i++)fl&=(!a[i]);
    // if(fl)return sub1::sovle();
    for(int i=2,j=0;i<=n;i++){
        while(j&&a[j+1]!=a[i])j=nxt[j];
        if(a[j+1]==a[i])j++;
        nxt[i]=j;
    }
    for(int i=0;i<n;i++){
        for(int j=1;j<=i;j++)b[j]=a[j];b[i+1]=a[i+1]^1;
        for(int j=0;j<=i;j++){
            bool fl=1;for(int k=1;k<=j;k++)fl&=(a[k]==b[i+1-j+k]);
            if(fl)to[i]=j;
        }
        vk[i]=0;
        for(int j=1;j<=i+1-to[i];j++){
            bool fl=0;for(int k1=j,k2=1;k1<=i+1&&k2<=n;k1++,k2++){
                if(b[k1]!=a[k2]){
                    if(b[k1]<a[k2])fl=1;
                    break;
                }
            }
            if(fl)vk[i]++;
        }
    }
    int val=0;
    for(int j=1;j<=n;j++)b[j]=a[j];
    for(int j=1;j<=n-nxt[n];j++){
        bool fl=0;for(int k1=j,k2=1;k1<=n&&k2<=n;k1++,k2++){
            if(b[k1]!=a[k2]){
                if(b[k1]<a[k2])fl=1;
                break;
            }
        }
        if(fl)val++;
    }
    // for(int i=0;i<=n;i++)cout<<to[i]<<" "<<vk[i]<<"\n";
    for(int len=n;len<=n+10+k/max(n-1,1);len++){
        // cout<<len<<"\n";
        memset(f,0,sizeof(f));
        f[0][0][0][0]=1;
        for(int i=1;i<=len;i++){
            for(int j=0;j<=k;j++){
                for(int l=0;l<n;l++){
                    for(int o:{0,1})if(f[i-1][j][l][o]){
                        // cout<<i-1<<" "<<j<<" "<<l<<" "<<o<<"\n";
                        for(int c:{0,1}){
                            int ll=(c==a[l+1])?(l+1<n?l+1:nxt[n]):to[l],oo=o|(c==a[l+1]&&l==n-1);
                            int jj=j+(c<a[l+1])*(l+1-ll)*(len-i+ll)+ll+(!l&&!ll&&c<a[1]);
                            if(c==a[l+1]&&l+1==n){
                                jj+=n-1-nxt[n];
                                // jj+=val*(len-i);
                            }
                            // if(c!=a[l+1]&&ll)jj+=vk[l]*(len-i+1);
                            // cout<<c<<" "<<jj<<" "<<ll<<" "<<oo<<" f\n";
                            if(jj<=k&&!f[i][jj][ll][oo]){
                                f[i][jj][ll][oo]=1;
                                pre[i][jj][ll][oo]={j,l,o,c};
                            }
                        }
                    }
                }
            }
        }
        int mn=k+1;
        int ii=len,jj,ll,oo,fl=0;
        for(int j=0;j<=k;j++){
            for(int l=0;l<n;l++)if(f[len][j][l][1]){
                int nj=j;
                mn=min(mn,nj);
                if(nj==k){
                    jj=j,ll=l,oo=1;
                    fl=1;break;
                }
            }
            if(fl)break;
        }
        if(mn>k)break;
        if(fl){
            // cout<<len<<"\n";
            while(ii){
                // cout<<ii<<" "<<jj<<" "<<ll<<" "<<oo<<"\n";
                auto [nj,nl,o,c]=pre[ii][jj][ll][oo];
                ans[ii]=c;
                ii--,jj=nj,ll=nl,oo=o;
            }
            for(int i=1;i<=len;i++)printf("%c",char(ans[i]+'0'));puts("");
            int val=chk(len);
            cerr<<val<<"\n";
            if(val!=k){
                // chk1(len);
                cerr<<TT<<" "<<"err\n";
                exit(0);
            }
            return ;
        }
    }
    puts("Impossible");
}

bool med;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    cerr<<(&mbe-&med)/1024.0/1024.0<<"\n";
    time_t st=clock();

    read();int T=read();
    for(int t=1;t<=T;t++)work(t);

    time_t ed=clock();
    cerr<<(ed-st)<<" ms\n";
}