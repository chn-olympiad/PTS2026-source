//退役了 退网了 说实在的 早就有这个念头了 没觉得对不起谁 对不起的可能只有自己吧
//老子才是老大
#include<bits/stdc++.h>
using namespace std;
const int N=205;
int n,m,k,a[N],b[N],c,t;
bool cmp(int l,int r){
    for(int i=1;i<=min(r-l+1,n);i++){
        if(a[i]<b[l+i-1])return 0;
        if(a[i]>b[l+i-1])return 1;
    }
    return r-l+1<n;
}
bool judge(){
    // cout<<"b";
    // for(int i=1;i<=m;i++)
    //     cout<<b[i]<<' ';
    // cout<<endl;
    bool flag=0;
    for(int i=1;i<=m-n+1;i++){
        bool ok=1;
        for(int j=1;j<=n;j++){
            if(b[i+j-1]!=a[j])ok=0;
        }
        if(ok)flag=1;
    }
    if(!flag)return 0;
    int cnt=0;
    for(int l=1;l<=m;l++){
        for(int r=l;r<=m;r++){
            if(cmp(l,r))cnt++;
        }
    }
    // puts(cnt==k?"OK":"fuck");
    return cnt==k;
}
void doit(){
    string s;
    cin>>n>>k;
    cin>>s;
    for(int i=1;i<=n;i++)
        a[i]=s[i-1];
    for(m=n;m<=15;m++){
        for(int s=0;s<1<<m;s++){
            for(int i=0;i<m;i++)
                b[i+1]=s>>i&1;
            if(judge()){
                for(int i=1;i<=m;i++)
                    cout<<b[i]<<' ';
                puts("");
                return;
            }
        }
    }
    puts("Impossible");
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while(t--)doit();
    return 0;
}