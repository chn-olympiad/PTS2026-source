#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read(){
    int x=0,f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        x=(x<<1)+(x<<3)+(c^48);
        c=getchar();
    }
    return x*f;
}
const int N=255;
int n,m,a[N],b[N];

int main(){
    c=read(),T=read();
    while(T--){
        n=read(),m=read();
        for(int i=1;i<=n;i++){
            a[i]=read();
        }
        for(int i=1;i<=m;i++){
            b[i]=read();
        }
        if(n==m){
            bool flag=1;
            for(int i=1;i<=n;i++){
                if(a[i]!=b[i]) flag=0,break;
            }

        }
    }
    return 0;
}
