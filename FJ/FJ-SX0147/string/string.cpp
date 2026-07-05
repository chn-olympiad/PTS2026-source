#include<bits/stdc++.h>
#define int long long
using namespace std;
int read();
int c,t,n,k,w[3010],f[3010][2],p[3010][2],q[3010][2],flag;
string s;
void solveb(){
    for(int i=0;i<=k;i++){
        f[i][0]=1e9;
        f[i][1]=1e9;
        if(i<n){
            w[i]=i*(i+1)/2;
        }
        else{
            w[i]=n*(n-1)/2+(n-1)*(i-(n-1));
        }
    }
    f[0][0]=0;
    for(int i=1;i<=k;i++){
        for(int j=1;j<=k&&w[j]<=i;j++){
            if(j<n){
                if(f[i-w[j]][0]+j+1<f[i][0]){
                    f[i][0]=f[i-w[j]][0]+j+1;
                    p[i][0]=j;
                }
                if(f[i-w[j]][1]+j+1<f[i][1]){
                    f[i][1]=f[i-w[j]][1]+j+1;
                    p[i][1]=j;
                    q[i][1]=1;
                }
            }
            else{
                if(f[i-w[j]][0]+j+1<f[i][1]){
                    f[i][1]=f[i-w[j]][0]+j+1;
                    p[i][1]=j;
                    q[i][1]=0;
                }
                if(f[i-w[j]][1]+j+1<f[i][1]){
                    f[i][1]=f[i-w[j]][1]+j+1;
                    p[i][1]=j;
                    q[i][1]=1;
                }
            }
        }
    }
    if(f[k][1]<1e8){
        int i=k,j=1;
        while(1){
            for(int d=0;d<p[i][j];d++){
                cout<<0;
            }
            int tmp=i;
            i=i-w[p[i][j]];
            j=q[tmp][j];
            if(i==0)break;
            cout<<1;
        }
        cout<<endl;
    }
    else{
        cout<<"Impossible"<<endl;
    }
}
void dfs(int x,string t){
    if(t.size()==x){
        int f=0,cnt=0;
        for(int i=0;i<x;i++){
            string tmp;
            for(int j=i;j<x;j++){
                tmp+=t[j];
                if(tmp==s)f=1;
                if(tmp<s)cnt++;
            }
        }
        if(f&&cnt==k){
            flag=1;
            cout<<t<<endl;
        }
        return;
    }
    dfs(x,t+'0');
    if(flag)return;
    dfs(x,t+'1');
}
void solvea(){
    flag=0;
    for(int i=n;i<=15;i++){
        dfs(i,"");
        if(flag)break;
    }
    if(!flag)cout<<"Impossible"<<endl;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        if(c<=3)solvea();
        else solveb();
    }
    return 0;
}
int read(){
    int ret=0,sg=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')sg=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        ret=ret*10+c-'0';
        c=getchar();
    }
    return ret*sg;
}
