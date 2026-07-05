#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
#define mod (998244353ll)
using namespace std;
int c,t,n,k,ans,tot,flg,p[25];
string s;
void dfs(int x){
    if(x==16)return;
    //if(x==n+1){
    //cout<<"====";
        //for(int i=0;i<x-1;i++)cout<<p[i];cout<<":\n";
        tot=0;flg=0;
        for(int i=0;i<x-1;i++){
            string u="";
            for(int j=i;j<x-1;j++){
                    //cout<<i<<"~"<<j<<":";
                if(p[j]==0)u=u+'0';
                else u=u+'1';
                //cout<<u<<"\n";
                if(s>u)tot++;
                else if(s==u)flg=1;
            }
        }
        //cout<<"tot="<<tot<<",flg="<<flg<<"\n";
        if(tot==k&&flg==1){
            ans=x-1;
            return;
        }
    //}
    //cout<<x-1<<"=0\n";
    if(ans!=0)return;
    p[x-1]=0;
    dfs(x+1);
    if(ans!=0)return;
    //cout<<x-1<<"=1\n";
    p[x-1]=1;
    dfs(x+1);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        ans=0;
        if(c<=3){
            dfs(1);
            if(ans!=0)for(int i=0;i<ans;i++)cout<<p[i];
            else cout<<"Impossible";
            cout<<"\n";
            continue;
        }
    }
    return 0;
}
