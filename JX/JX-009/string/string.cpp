#include<bits/stdc++.h>
#define SX2026 using
#define RP namespace
#define PLUSPLUS std
SX2026 RP PLUSPLUS;
#define debug(x) cout<<"clock="<<clock()<<" "<<#x<<"="<<(x)<<'\n'
inline int rd(){int x=0,f=1;char ch=getchar();for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;for(;isdigit(ch);ch=getchar())x=(x<<3)+(x<<1)+(ch^48);return x*f;}
constexpr int N=20,NA=3005;
const string imp="Impossible";
int a[N],seq[N],n,k;
int w[NA],c[NA],f[NA][NA];
string s,ans;
void iddfs(int lyr,int LYR){
    if(!ans.empty())return;
    if(lyr>LYR){
        int flag=0,cnt=0;
        for(int i=1;i<=LYR;++i){
            string nw;
            for(int j=i;j<=LYR;++j){
                nw.push_back(seq[j]^48);
                if(nw<s)++cnt;
                else if(nw==s)flag=1;
            }
        }if(flag&&cnt==k)for(int i=1;i<=LYR;++i)ans.push_back(seq[i]^48);
        return;
    }seq[lyr]=0,iddfs(lyr+1,LYR);
    seq[lyr]=1,iddfs(lyr+1,LYR);
}void solve1(){
    n=rd(),k=rd();cin>>s;
    ans.clear();
    for(int i=1;i<=n;++i)a[i]=s[i-1]^48;
    for(int i=n;i<=15;++i)if(ans.empty())iddfs(1,i);
    cout<<(ans.empty()?imp:ans)<<'\n';
}void solve2(){
    n=rd(),k=rd();cin>>s;
    if(n==1)return cout<<imp<<'\n',void();
    ans.clear();
    int wpc=0;
    for(int i=1;;++i){
        int nw=0;
        for(int j=1,t=i;j<n&&t>=1;++j,--t)nw+=t;
        if(nw>k)break;
        c[++wpc]=i+1,w[wpc]=nw;
        //debug(c[wpc]),debug(w[wpc]);
    }memset(f,63,sizeof f);int inf=**f;
    //for(int i=1;i<=wpc;++i)w[i]=rd(),c[i]=rd();
    for(int i=1;i<=wpc;++i){
        f[i][0]=0;
        for(int j=1;j<=k;++j){
            f[i][j]=f[i-1][j];
            if(j>=w[i])f[i][j]=min(f[i][j],f[i][j-w[i]]+c[i]);
        }
    }//
    //for(int i=1;i<=n;++i)for(int j=0;j<=k;++j)cout<<f[i][j]<<" \n"[j==k];
    //cout<<ans<<'\n';
    if(f[wpc][k]==inf)return cout<<imp<<'\n',void();
    vector<int>v;
    int nw=k,flag=0;
    for(int i=wpc;i>=1;--i){
        while(1){
            if(nw>=w[i]&&f[i][nw]==f[i][nw-w[i]]+c[i])v.push_back(i),nw-=w[i];
            else break;
        }
    }for(auto i:v){
        if(i>=n)flag=1;
        while(i--)ans.push_back('0');
        ans.push_back('1');
    }ans.pop_back();
    cout<<(flag?ans:imp)<<'\n';
}void solve3(){
    //luangaozuofa
    n=rd();int _k=rd();cin>>s;ans.clear();
    for(int s=1;s<=240;++s){
        for(int i=0;i<=80&&i<=s;++i){
            for(int j=0;j<=80&&i+j<=s;++j){
                for(int k=0;k<=80&&i+j+k<=s;++k){
                    int l=s-i-j-k;
                    if(l<0||l>80)continue;
                    int t=(s*(s+1))>>1;
                    if(j>=n){
                        int suf=k+l;
                        t-=(((suf<<1)+j-n+2)*(j-n+1))>>1;
                    }if(l>=n){
                        int suf=0;
                        t-=(((suf<<1)+l-n+2)*(l-n+1))>>1;
                    }if(t==_k&&(j>=n||l>=n)&&(!(j>=n&&k==0))){
//                        debug(t),debug(k);
//                        debug("type=1");
//                        debug(i),debug(j),debug(k),debug(l);
                        while(i--)ans.push_back('0');
                        while(j--)ans.push_back('1');
                        while(k--)ans.push_back('0');
                        while(l--)ans.push_back('1');
                        return cout<<ans<<'\n',void();
                    }t=(s*(s+1))>>1;
                    if(i>=n){
                        int suf=j+k+l;
                        t-=(((suf<<1)+i-n+2)*(i-n+1))>>1;
                    }if(k>=n){
                        int suf=l;
                        t-=(((suf<<1)+k-n+2)*(k-n+1))>>1;
                    }if(t==_k&&(i>=n||k>=n)&&(!(i>=n&&j==0))){
//                        debug("type=2");
//                        debug(i),debug(j),debug(k),debug(l);
                        while(i--)ans.push_back('1');
                        while(j--)ans.push_back('0');
                        while(k--)ans.push_back('1');
                        while(l--)ans.push_back('0');
                        return cout<<ans<<'\n',void();
                    }
                }
            }
        }
    }cout<<imp<<'\n';
}signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c=rd();int T=rd();
    while(T--){
        if(c<=3)solve1();
        else if(c<=6)solve2();
        else solve3();
    }
}
/*
0 90
1 1
0


0 1
2 6
11
*/
