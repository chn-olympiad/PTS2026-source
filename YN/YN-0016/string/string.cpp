#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
typedef long long LL;
const int N=1e5+10;
namespace problem{
int n,k;
std::string s,ss;
int f[N],g[N];
void subtaskB(){
    if(n==1 || k<(2+n)*(n-1)/2){
        std::cout<<"Impossible\n";
        return ;
    }
    k-=(2+n)*(n-1)/2;
    //std::cout<<k<<" ";
    for(int i=0;i<=k;i++)f[i]=g[i]=inf;
    f[0]=g[0]=0;
    for(int i=1;i<n;i++){
        for(int j=1;j<=k;j++){
            if(j-i*(i+1)/2>=0){
                if(f[j-i*(i+1)/2]+i+1<f[j]){
                    f[j]=f[j-i*(i+1)/2]+i+1;
                    g[j]=i;
                }
            }
        }
    }
//    for(int i=1;i<=k;i++){
//        std::cout<<i<<" "<<f[i]<<"\n";
//    }
    int ct0=0;
    for(int i=0;i<=k/(n-1);i++){
        //std::cout<<i+f[k-i*(n-1)]<<" ";
        if(ct0+f[k-ct0*(n-1)]>i+f[k-i*(n-1)]){
            ct0=i;
        }
    }
    //std::cout<<ct0<<" "<<k-ct0*(n-1)<<" "<<f[k-ct0*(n-1)]<<"ct\n";
    k-=ct0*(n-1);
    while(k>0){
        for(int i=1;i<=g[k];i++)std::cout<<0;
        std::cout<<1;
        k-=g[k]*(g[k]+1)/2;
    }
    for(int i=1;i<=ct0;i++)std::cout<<0;
    std::cout<<ss<<"\n";
}
void bl(){
    for(int o=n;o<=15;o++){
        for(int q=0;q<(1<<o);q++){
            std::string t;
            for(int j=0;j<o;j++){
                if(q&(1<<j)){
                    t+='1';
                }else{
                    t+='0';
                }
            }
            bool fg=0;
            for(int i=0;i<o-n+1;i++){
                if(t.substr(i,n)==ss){
                    fg=1;
                    break;
                }
            }
            if(fg){
                int cnt=0;
                for(int l=1;l<=o;l++){
                    for(int i=0;i<o-l+1;i++){
                        if(t.substr(i,l)<ss)cnt++;
                    }
                }
                if(cnt==k){
                    std::cout<<t<<"\n";
                    return ;
                }
            }
        }
    }
    std::cout<<"Impossible\n";
}
void solve(){
    int C,T;
    std::cin>>C>>T;
    while(T--){
        std::cin>>n>>k>>s;
        ss=s;
        s=' '+s;
        bool all0=1,all1=1;
        for(int i=1;i<=n;i++){
            if(s[i]=='0')all1=0;
            if(s[i]=='1')all0=0;
        }
        if(all0){
            subtaskB();
        }else{
            bl();
        }
    }
}
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    std::ios::sync_with_stdio(0);
    std::cout.tie(0);
    std::cin.tie(0);

    problem::solve();
    return 0;
}
