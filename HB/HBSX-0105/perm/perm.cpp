#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
constexpr int N = 3e4 + 10;
int ans[N],f[N];
vector<int> re;
void init(int c, int t){
    return;
}
vector<int> perm(int n){
    // freopen("1.out","w",stdout);
    re.clear();
    memset(f,0,sizeof(f)),memset(ans,-1,sizeof(ans));
    ans[0]=query(1,n-1),ans[n-1]=query(0,n-2),f[ans[0]]=1,f[ans[n-1]]=1;
    if(ans[0]+ans[n-1]==1){
        re.push_back(ans[0]);
        for(int i=1;i<=n-2;++i) re.push_back(i+1);
        re.push_back(ans[n-1]);
        return re;
    }
    int st=1,ed=n-2,l=2,up=n*2;
    while(st<=ed && l<n){
        int a=query(0,ed-1),b=query(st+1,n-1),f1=0,f2=0;
        // cout<<st<<' '<<ed<<' '<<0<<' '<<ed-1<<' '<<a<<' '<<st+1<<' '<<n-1<<' '<<b<<'\n';
        if(!f[a]) {ans[ed]=a,--ed,f[a]=1,++f1;/*cout<<"have 1"<<'\n';*/} else --ed;
        if(!f[b]) {ans[st]=b,++st,f[b]=1,++f2;/*cout<<"have 2"<<'\n';*/} else ++st;
        // if(!(f1+f2)) ++st,--ed;
        // l+=2; 
    }
    // cout<<st<<' '<<ed<<'\n';
    for(int i=0;i<n;++i) if(ans[i]==-1) for(int j=0;j<n;++j) if(!f[j]) {ans[i]=j,f[j]=1;break;}
    // for(int i=0;i<n;++i) cout<<ans[i]<<' ';
    // cout<<'\n';
    for(int i=0;i<n;++i) re.push_back(ans[i]);
    return re;
}
