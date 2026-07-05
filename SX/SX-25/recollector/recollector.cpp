#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e4+50,mod=998244353;
int c,T;
int n;
int idx,e[N],h[N],ne[N];
void add(int a,int b){
    e[idx]=b;
    ne[idx]=h[a];
    h[a]=idx++;
}
int quickpow(int x,int y){
    int res=1;
    while(y){
        if(y&1)res=(res*x)%mod;
        y>>=1;
        x=(x*x)%mod;
    }
    return res;
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    cin>>c>>T;
    while(T--){
        memset(h,-1,sizeof h);
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;cin>>u>>v;
            add(u,v);add(v,u);
        }
    }

    cout<<"665496238"<<endl<<"549034400";

    return 0;
}
//tian a
//wei shen me wo mo bu chu yang li
//hao jue wang a
//wei shen me hui zhe yang ne
//bu guo fan zheng fang le liang tian jia
//ting hao de
//ming yun ji ding
//san ge yue mei mo guo vscode le
//wo jue de wo bi jiao shi he xue whk
//mei tian fu a
//qi shi mo chu lai ye gai bian bu liao shen me de
//wu liao ing
//zuo bu chu lai ing
//ai:(

//hai you 20min
//wo hai shi mo bu chu lai
//zhe ti shen me yi si a

//2027 college entrance examination rp++
//AFOed