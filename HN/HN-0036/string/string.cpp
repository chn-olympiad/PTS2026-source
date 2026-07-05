#include<bits/stdc++.h>
using namespace std;
const int N=1e4+10;
int C,t,n,k,op,tmp,num,a[N],ans[N];
string s,c;
void calc(){if(c<s)num++;if(c==s)op=1;}
bool check(int wz){
    num=0,op=0;
    for(int i=1;i<=wz;i++){
        c=(char)(a[i]+'0'),calc();
        for(int j=i+1;j<=wz;j++)c+=(char)(a[j]+'0'),calc();
    }
    // cout<<num<<" "<<k<<" "<<op<<"\n";
    return (num==k)&op;
}
void ck(int wz){
    if(check(wz)==0)return;
    if(wz<tmp||tmp==-1){
        tmp=wz;
        for(int i=1;i<=tmp;i++)ans[i]=a[i];
    }
    return;
}
void dfs(int wz){
    if(wz>15||(wz>tmp&&tmp!=-1))return;
    if(wz-1>=n)ck(wz-1);
    dfs(wz+1);
    a[wz]=1;
    dfs(wz+1);
    a[wz]=0;
}
void solve(){
    cin>>n>>k>>s,tmp=-1;
    dfs(1);
    if(tmp==-1)cout<<"Impossible\n";
    else{for(int i=1;i<=tmp;i++)cout<<ans[i];cout<<"\n";}
    return;
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>t;
    while(t--)solve();    
    return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
