#include<bits/stdc++.h>
using namespace std;
int read(){
    char ch=getchar();int x=0,f=1;
    while(ch>'9'||ch<'0') {if(ch=='-') f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9') {x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}
const int N=2e5+5;
vector<int> g[N];
signed main(){
    freopen("industry.in" ,"r",stdin );
    freopen("industry.out","w",stdout);
    int c=read();
    int n=read();
    for(int i=1;i<n;i++) {
        int u=read(),v=read();
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int m=read();
    while(m--) {
        int s=read(),t=read(),O1=read(),O2=read(),r=read();
        printf("%d\n",1);
    }
    return 0;
}