#include<bits/stdc++.h>
using namespace std;
const int N=2010;
int c,t,n,k;
int f[N],pre[N];
string s,ans;
int check(string x){
    int sum=0,op=0;
    for(int i=0;i<x.size();i++){
        string vis="";
        for(int j=i;j<x.size();j++){
            vis+=x[j];
            sum+=(vis<s);
            op|=(vis==s);
        }
    }
    return sum==k&&op;
}
void dfs(int x,string vis){
    if(check(vis))ans=vis;
    if(!x||ans!="")return;
    dfs(x-1,vis+'0');
    dfs(x-1,vis+'1');
}
int val(int x){
    if(x<n)return x*(x+1)/2;
    return (x-n+1)*(n-1)+n*(n-1)/2;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        if(c<=3){
            ans="";dfs(15,"");
            if(ans!="")cout<<ans<<endl;
            else cout<<"Impossible"<<endl;
            continue;
        }
        if(c>=4&&c<=6){
            for(int i=0;i<=k;i++)
            f[i]=1e9;
            for(int i=n;val(i)<=k;i++)
            f[val(i)]=pre[val(i)]=i;
            for(int i=1;i<=k;i++)
            for(int j=1;val(j)<=i;j++)
            if(f[i-val(j)]+j+1<f[i]){
                f[i]=f[i-val(j)]+j+1;
                pre[i]=j;
            }
            if(f[k]==1e9){
                cout<<"Impossible"<<endl;
                continue;
            }
            while(k){
                for(int i=1;i<=pre[k];i++)
                cout<<0;
                if(k-val(pre[k]))cout<<1;
                if(pre[k]==0)return 0;
                k-=val(pre[k]);
            }
            cout<<endl;
            continue;
        }
    }
    return 0;
}
