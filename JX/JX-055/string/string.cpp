#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=3000,inf=1e9;
int c,T,n,k,v[N],f[N],g[N],ans[N],a[N],jsq,fl;
char s[N],t[N],tt[N];
int ck1(int lim){
    for(int l=1;l+n-1<=lim;l++){
        int ok=1;
        for(int j=l;j<=l+n-1;j++){
            if(s[j-l+1]!=t[j]){
                ok=0;
                break;
            }
        }
        if(ok)return 1;
    }
    return 0;
}
int ck2(int l,int r){
    int nn=r-l+1;
    if(nn<n){
        for(int i=1;i<=nn;i++){
            if(s[i]<t[l+i-1])return 0;
            if(s[i]>t[l+i-1])return 1;
        }
        return 1;
    }
    for(int i=1;i<=n;i++){
        if(s[i]<t[l+i-1])return 0;
        if(s[i]>t[l+i-1])return 1;
    }
    return 0;
}
void dfs(int p,int lim){
    if(fl)return;
    if(p>lim){
        if(!ck1(lim))return;
        int num=0;
        for(int l=1;l<=lim;l++){
            for(int r=l;r<=lim;r++){
                num+=ck2(l,r);
            }
        }
        if(num==k){
            fl=1;
            for(int i=1;i<=lim;i++)tt[i]=t[i];
            return;
        }
        return;
    }
    t[p]='0';
    dfs(p+1,lim);
    t[p]='1';
    dfs(p+1,lim);
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    if(c<=3){
        while(T--){
            cin>>n>>k;
            cin>>s+1;
            for(int i=n;i<=15;i++){
                fl=0;
                dfs(1,i);
                if(fl){
                    for(int j=1;j<=i;j++){
                        cout<<tt[j];
                    }
                    cout<<'\n';
                    break;
                }
            }
            if(!fl)cout<<"Impossible\n";
        }
        return 0;
    }
    while(T--){
        cin>>n>>k;
        cin>>s+1;
        if((n+2)*(n-1)/2>k||n==1){
            cout<<"Impossible\n";
            continue;
        }
        for(int l=1;l<N;l++){
            if(l>=n)v[l]=(2*l-n+2)*(n-1)/2;
            else v[l]=l*(l+1)/2;
        }
        for(int i=1;i<=k;i++)f[i]=inf;
        for(int i=1;i<=k;i++){
            for(int j=1;v[j]<=i;j++){
                if(f[i]>f[i-v[j]]+j+1){
                    f[i]=f[i-v[j]]+j+1;
                    g[i]=i-v[j];
                    ans[i]=j;
                }
            }
        }
        int p=k;
        jsq=0;
        while(1){
            if(p==0)break;
            a[++jsq]=ans[p];
            p=g[p];
        }
        for(int i=1;i<=jsq;i++){
            for(int j=1;j<=a[i];j++){
                cout<<0;
            }
            if(i!=jsq)cout<<1;
        }
        cout<<'\n';
    }
    return 0;
}
