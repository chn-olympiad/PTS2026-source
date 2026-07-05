#include<bits/stdc++.h>
using namespace std;
#define spc putchar(' ')
#define enl putchar('\n')
int read(){
    int res=0,f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        res=(res<<3)+(res<<1)+(c^48);
        c=getchar();
    }
    return res*f;
}
const int N=255;
int n,m;
int a[N],b[N];
void solve(){
    n=read();m=read();
    for(int i=1;i<=n;i++)a[i]=read();
    for(int i=1;i<=m;i++)b[i]=read();
    int t1=0,t2=0;
    for(int i=1;i<=n;i++)t1^=a[i];
    for(int i=1;i<=m;i++)t2^=b[i];
    if(t1!=t2){
        puts("No");
        return;
    }
    if(n-m<=16){
        int t=n-m;
        deque<int>dq;
        for(int i=0;i<(1<<t);i++){
            dq.clear();
            for(int j=1;j<=n;j++)dq.push_back(a[j]);
            for(int j=1;j<=t;j++){
                if(i&(1<<(j-1))){
                    int u=(int)dq.back();dq.pop_back();
                    int v=(int)dq.back();dq.pop_back();
                    dq.push_front(u^v);
                }
                else{
                    int u=(int)dq.front();dq.pop_front();
                    int v=(int)dq.front();dq.pop_front();
                    dq.push_back(u^v);
                }
            }
            bool fl=0;
            for(int i=0;i<m;i++)
                if(dq[i]!=b[i+1])fl=1;
            if(!fl){
                puts("Yes");
                for(int j=1;j<=t;j++){
                    if(i&(1<<(j-1))){
                        putchar('2'),spc;
                    }
                    else{
                        putchar('1'),spc;
                    }
                }
                enl;
                return;
            }
        }
        puts("No");
    }
    else{
        puts("Yes");
        enl;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    c=read();T=read();
    while(T--){
        solve();
    }
    return 0;
}