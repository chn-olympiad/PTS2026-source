#include <bits/stdc++.h>
using namespace std;
#define ll long long
inline ll read(){
    ll x=0; char ch; bool f=0;
    while(((ch=getchar())<'0'||ch>'9')&&ch!='-') ;
    if(ch=='-') f=1;
    else x=(ch^48);
    while((ch=getchar())>='0'&&ch<='9') x=(x<<1)+(x<<3)+(ch^48);
    return f?-x:x;
}
bool st1;
const int N=1e3+55;
int ans[N];
void pr(int le){
    if(le==-1){
        printf("No\n"); return;
    }
    printf("Yes\n");
    for(int i=1;i<=le;i++) printf("%d ",ans[i]); printf("\n");
}
ll sa[N];
struct stra{
    int n,m;
    ll a[N],b[N];
    void re(){
        n=read(),m=read();
        for(int i=1;i<=n;i++) a[i]=read();
        for(int i=1;i<=m;i++) b[i]=read();
    }
    void sol1(){
        for(int S=0;S<(1<<n-m);S++){
            int l=n+n+1,r=n+n+n;
            for(int i=1;i<=n;i++) a[l+i-1]=a[i];
            for(int i=0;i<n-m;i++){
                if(!(S&(1<<i))) a[++r]=(a[l]^a[l+1]),l+=2;
                else a[--l]=(a[r]^a[r-1]),r-=2;
            }
            int ok=1;
            for(int i=l;i<=r;i++) ok&=(b[i-l+1]==a[i]);
            if(ok){
                printf("Yes\n");
                for(int i=0;i<n-m;i++) printf("%d ",1+((S>>i)&1)); printf("\n");
                return;
            }
        }
        printf("No\n");
    }
    void sol(){
        ll s1=0,s2=0;
        for(int i=1;i<=n;i++) s1^=a[i];
        for(int i=1;i<=m;i++) s2^=b[i];
        if(s1!=s2){
            pr(-1); return;
        }
        for(int i=1;i<=n-m;i++) ans[i]=1;
        if(m==1){
            pr(n-m);
            return;
        }
        // int bz=(n>=3&&m>=3);
        // for(int i=1;i<=n;i++){
        //     if(i<=3) 
        // }
        if(m==2){
            int ok=0;
            for(int i=1;i<=n;i++) a[i+n]=a[i];
            for(int i=1;i<=n+n;i++) sa[i]=sa[i-1]^a[i];
            for(int l=1;l<=n;l++){
                for(int r=l;r<=n+n;r++){
                    if(r-l+1<n&&(r-l+1)%3==1&&l==1&&(sa[r]^sa[l-1])==b[1]){
                        // cout<<n%3<<": "<<l<<","<<r-l+1<<": ";
                        int cnt=0;
                        for(int i=1;i<=r/3;i++){
                            ans[++cnt]=1;
                            ans[++cnt]=1;
                            ans[++cnt]=2;
                        }
                        for(int i=1;i<=(n-r+1)/3;i++){
                            ans[++cnt]=2;
                            ans[++cnt]=2;
                            ans[++cnt]=1;
                        }
                        ok=1;
                    }
                }
            }
            if(ok) pr(n-m);
            else pr(-1);
        }
    }
}f1[1005];
int n;
// set<vector<vector<int> > > S;
// void dfs(vector<vector<int> > V){
//     for(int i=0;i<V.size();i++){
//         sort(V[i].begin(),V[i].end());
//     }
//     if(V.size()==2) S.insert(V);
//     // cout<<V.size()<<"---------------------\n";
//     //     for(int j:V[i]) cout<<j<<","; puts("");
//     // }
//     // puts("--------------------------------\n");
//     if(V.size()<=1) return;
//     vector<int> nw; nw.clear();
//     vector<vector<int> > L; L.clear();
//     for(int i=2;i<V.size();i++) L.push_back(V[i]);
//     for(int i=0;i<2;i++){
//         for(int j:V[i]) nw.push_back(j);
//     }
//     L.push_back(nw);
//     dfs(L);
//     L.clear(),nw.clear();
//     for(int i=1;i<=2;i++){
//         for(int j:V[V.size()-i]) nw.push_back(j);
//     }
//     L.push_back(nw);
//     for(int i=0;i<V.size()-2;i++) L.push_back(V[i]);
//     dfs(L);
// }
bool st2;
int main(){
    // cout<<(&st1-&st2)/1024/1024; return 0;
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    // n=7; vector<int> nw; nw.clear();
    // vector<vector<int> > L; L.clear();
    // for(int i=0;i<n;i++){
    //     nw.clear(); nw.push_back(i+1);
    //     L.push_back(nw);
    // }
    // dfs(L);
    // for(vector<vector<int> > V:S){
    //     cout<<V.size()<<"---------------------\n";
    //     for(int i=0;i<V.size();i++){
    //         sort(V[i].begin(),V[i].end());
    //         for(int j:V[i]) cout<<j<<","; puts("");
    //     }
    //     puts("--------------------------------\n");
    // }
    // return 0;
    int c=read(),T=read();
    for(int i=1;i<=T;i++){
        f1[i].re();
    }
    int F1=(T<=1e3);
    for(int i=1;i<=T;i++){
        F1&=(f1[i].n<=16&&f1[i].m<=16);
    }
    if(F1){
        for(int i=1;i<=T;i++) f1[i].sol1();
        return 0;
    }
    for(int i=1;i<=T;i++){
        f1[i].sol();
    }
    return 0;
}
/*
hua cheng huan
1,2,3,4...n
3,4...n,(12)
(n-1,n),1,2,3...n-2
yi ge ge ban,zai zhe sao
mei ci wang yi ge fang xiang sao guo liang ge,ba ta men bing qi lai

qi dian:
zhong dian:
check:

*/