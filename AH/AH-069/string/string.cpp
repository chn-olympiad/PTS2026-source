#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,T,n,k,o;
char s[205],s1[205];
string t,ty;
void dfs(int x,int mx){
    if(o)return;
    if(x==mx+1){
        int u=0;
        for(int i=1;i<=mx-n+1;i++){
            int ut=1;
            for(int j=i;j<=i+n-1;j++){
                if(s1[j]!=s[j-i+1])ut=0;
            }
            u|=ut;
        }
        if(u){
            int tt=0;
            for(int i=1;i<=mx;i++){
                int u=0,ss=0;
                for(int j=i;j<=mx;j++){
                    if(u)ss++;
                    else{
                        if(s[j-i+1]<s1[j])break;
                        if(s[j-i+1]>s1[j])u=1,ss++;
                        else if(j-i+1!=n)ss++;
                    }
                }tt+=ss;
            }
            if(tt==k){
                for(int i=1;i<=mx;i++)cout<<s1[i];
                cout<<"\n";
                o=1;
                return;
            }
        }
        return;
    }
    s1[x]='0';
    dfs(x+1,mx);
    s1[x]='1';
    dfs(x+1,mx);
    s1[x]='0';
}
int as(int n,int x){
    int s=0;
    for(int i=1;i<=min(n-1,x);i++)s+=x-i+1;
    return s;
}
void ddd(int k){
    if(k==0){
        if(ty==""){
            ty=t;
        }else{
            if(t.size()<ty.size())ty=t;
        }
        return;
    }
    int u=0;
    for(int i=1;;i++){
        if(i<n)u+=i;
        else u+=n-1;
        if(u>k){
            if(i<n)u-=i;
            else u-=n-1;
            i--;
            k-=u;
            string o=t;int it=i;
            while(it--)t+="0";
            if(k)t+="1";
            ddd(k);
            k+=u;
            t=o;
            if(i<n)u-=i;
            else u-=n-1;int tt=0;
            i--;
            if(!i)break;
            k-=u;
            o=t;
            while(i--)t+="0";
            if(k)t+="1";
            ddd(k);
            t=o;
            break;
        }
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;
    if(c==4||c==5||c==6){
        while(T--){
            cin>>n>>k;cin>>(s+1);ty="";
            if(n==1){
                cout<<"Impossible\n";
                continue;
            }
            int ss=as(n,n);
            if(ss==k){
                cout<<(s+1)<<"\n";
                continue;
            }
            if(ss>k){
                cout<<"Impossible\n";
                continue;
            }
            ddd(k);
            cout<<ty<<"\n";
        }
        return 0;
    }
    while(T--){
        cin>>n>>k;
        cin>>(s+1);
        if(n==1||n>15){
            cout<<"Impossible\n";
            continue;
        }
        for(int i=n;i<=15;i++){
            o=0;
            dfs(1,i);
            if(o)break;
            if(i==15)cout<<"Impossible\n";
        }
    }
    return 0;
}
