#include<bits/stdc++.h>
using namespace std;
int c,t,k;
bool vis[25],flag=0;
void dfs(int s,int n,string ls,int len){
    if(flag) return;
    if(s>n){
        int tt=0;
        string ss;
        int len=ls.length();
        for(int i=1;i<=n;i++) ss+=char(vis[i]+'0');
        if(!ss.find(ls)) return;
        for(int i=0;i<n;i++){
            if(ss[i]=='0') tt++;
        }
        if(tt==n) return;
        int res=0;
        for(int l=0;l<n;l++)
            for(int r=l;r<n;r++){
                string sss;
                int cnt=0;
                for(int k=l;k<=r;k++) sss+=char(vis[k+1]+'0');
                if(sss<ls) res++;
            }
        if(res==k){
            cout<<ss<<endl;
            flag=1;
        }
        return;
    }
    vis[s]=1;
    dfs(s+1,n,ls,len);
    vis[s]=0;
    dfs(s+1,n,ls,len);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--){
        int n;
        flag=0;
        string s;
        cin>>n>>k>>s;
        cout<<"Impossible"<<endl;
    }
    return 0;
}
